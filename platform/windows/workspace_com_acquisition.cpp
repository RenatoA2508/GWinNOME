#include "workspace_com_acquisition.hpp"
#include "observation.hpp"

#include <bcrypt.h>
#include <objidl.h>
#include <servprov.h>
#include <wrl/client.h>
#include <ostream>

namespace gwin::windows {
namespace {
using Microsoft::WRL::ComPtr;

// D299 permits these three candidate identifiers for acquisition only.
constexpr GUID immersive_shell{0xc2f03a33, 0x21f5, 0x47fa, {0xb4, 0xbb, 0x15, 0x63, 0x62, 0xa2, 0xf2, 0x39}};
constexpr GUID desktop_service{0xc5e0cdca, 0x7b6e, 0x41b2, {0x9f, 0xc4, 0xd9, 0x39, 0x75, 0xcc, 0x46, 0x7b}};
constexpr GUID desktop_interface{0x53f5ca0b, 0x158f, 0x4124, {0x90, 0x0c, 0x05, 0x71, 0x58, 0x06, 0x0b, 0x27}};
constexpr DWORD activation_context =
    CLSCTX_LOCAL_SERVER | CLSCTX_NO_CODE_DOWNLOAD | CLSCTX_DISABLE_AAA;
constexpr std::uint64_t shell_version = (std::uint64_t{10} << 48) | (std::uint64_t{26100} << 16) | 10248;
constexpr qualification::Build g16{26300, 10251, IMAGE_FILE_MACHINE_AMD64, {shell_version, shell_version, shell_version}};

bool registry_string(const wchar_t* key, const wchar_t* name, const wchar_t* expected) {
    wchar_t value[MAX_PATH]{};
    DWORD bytes = sizeof(value);
    return RegGetValueW(HKEY_CLASSES_ROOT, key, name, RRF_RT_REG_SZ, nullptr, value, &bytes) == ERROR_SUCCESS &&
        CompareStringOrdinal(value, -1, expected, -1, TRUE) == CSTR_EQUAL;
}

bool absent_key(const wchar_t* key) {
    HKEY handle{};
    const auto result = RegOpenKeyExW(HKEY_CLASSES_ROOT, key, 0, KEY_READ, &handle);
    if (handle) RegCloseKey(handle);
    return result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND;
}

bool absent_value(const wchar_t* key, const wchar_t* name) {
    DWORD bytes{};
    const auto result = RegGetValueW(HKEY_CLASSES_ROOT, key, name, RRF_RT_ANY, nullptr, nullptr, &bytes);
    return result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND;
}

bool pinned_file(const std::wstring& path, std::string_view expected) {
    const auto raw = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                 nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return false;
    const Handle file(raw);
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(raw, &size) || size.QuadPart <= 0 || size.QuadPart > 64 * 1024 * 1024) return false;
    BCRYPT_ALG_HANDLE algorithm{};
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0) return false;
    const std::unique_ptr<void, decltype([](void* a) { BCryptCloseAlgorithmProvider(a, 0); })> provider(algorithm);
    BCRYPT_HASH_HANDLE hash{};
    if (BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0) < 0) return false;
    const std::unique_ptr<void, decltype([](void* h) { BCryptDestroyHash(h); })> digest(hash);
    std::array<UCHAR, 64 * 1024> buffer{};
    auto remaining = static_cast<std::uint64_t>(size.QuadPart);
    while (remaining) {
        const auto count = static_cast<DWORD>((std::min)(remaining, std::uint64_t{buffer.size()}));
        DWORD read{};
        if (!ReadFile(raw, buffer.data(), count, &read, nullptr) || read != count ||
            BCryptHashData(hash, buffer.data(), read, 0) < 0) return false;
        remaining -= read;
    }
    DWORD tail{};
    if (!ReadFile(raw, buffer.data(), 1, &tail, nullptr) || tail) return false;
    std::array<UCHAR, 32> bytes{};
    if (BCryptFinishHash(hash, bytes.data(), static_cast<ULONG>(bytes.size()), 0) < 0 ||
        expected.size() != 2 * bytes.size()) return false;
    constexpr std::string_view hex = "0123456789abcdef";
    for (std::size_t i = 0; i < bytes.size(); ++i)
        if (expected[2 * i] != hex[bytes[i] >> 4] || expected[2 * i + 1] != hex[bytes[i] & 15]) return false;
    return true;
}

HRESULT interface_result(HRESULT hr, const void* pointer) {
    if (FAILED(hr)) return hr;
    if (hr != S_OK) return E_UNEXPECTED;
    return pointer ? S_OK : E_POINTER;
}

bool loaded_client_proxy() {
    wchar_t path[MAX_PATH]{}, system[MAX_PATH]{};
    const auto dll = GetModuleHandleW(L"ActXPrxy.dll");
    const auto length = GetSystemDirectoryW(system, MAX_PATH);
    const auto loaded = dll ? GetModuleFileNameW(dll, path, MAX_PATH) : 0;
    return length && length < MAX_PATH && loaded && loaded < MAX_PATH &&
        CompareStringOrdinal(path, -1, (std::wstring(system) + L"\\ActXPrxy.dll").c_str(), -1, TRUE) == CSTR_EQUAL;
}

void inspect_binding(IUnknown* candidate, WorkspaceAcquisition& result) {
    result.client_proxy = loaded_client_proxy();
    result.service_blanket = CoQueryProxyBlanket(candidate, nullptr, nullptr, nullptr,
                                                 &result.service_authn_level, nullptr, nullptr, nullptr);
    ComPtr<IRpcOptions> options;
    const auto queried = candidate->QueryInterface(IID_PPV_ARGS(options.GetAddressOf()));
    result.rpc_options = interface_result(queried, options.Get());
    if (FAILED(result.rpc_options)) return;
    ULONG_PTR locality{};
    result.locality_read = options->Query(candidate, COMBND_SERVER_LOCALITY, &locality);
    if (result.locality_read == S_OK && locality <= SERVER_LOCALITY_REMOTE)
        result.locality = static_cast<DWORD>(locality);
}

void probe(WorkspaceAcquisition& result) {
    APTTYPE type{APTTYPE_CURRENT};
    APTTYPEQUALIFIER qualifier{};
    result.apartment_read = CoGetApartmentType(&type, &qualifier);
    if (result.apartment_read != S_OK) return;
    result.apartment = static_cast<DWORD>(type);
    result.apartment_qualifier = static_cast<DWORD>(qualifier);
    if (type != APTTYPE_MTA) return;
    ComPtr<IServiceProvider> provider;
    const auto activation = CoCreateInstance(immersive_shell, nullptr, activation_context, IID_PPV_ARGS(provider.GetAddressOf()));
    result.activation = interface_result(activation, provider.Get());
    if (FAILED(result.activation)) return;
    result.provider_blanket = CoQueryProxyBlanket(provider.Get(), nullptr, nullptr, nullptr,
                                                  &result.provider_authn_level, nullptr, nullptr, nullptr);

    // Treat the acquired pointers only as IUnknown. No declaration of the private vtable is present.
    void* raw{};
    const auto service = provider->QueryService(desktop_service, desktop_interface, &raw);
    result.service = interface_result(service, raw);
    ComPtr<IUnknown> candidate;
    if (SUCCEEDED(service)) candidate.Attach(static_cast<IUnknown*>(raw));
    if (FAILED(result.service)) return;
    ComPtr<IUnknown> canonical;
    const auto identity = candidate.As(&canonical);
    result.identity = interface_result(identity, canonical.Get());
    if (FAILED(result.identity)) return;
    raw = nullptr;
    const auto again = canonical->QueryInterface(desktop_interface, &raw);
    result.interface_again = interface_result(again, raw);
    ComPtr<IUnknown> roundtrip;
    if (SUCCEEDED(again)) roundtrip.Attach(static_cast<IUnknown*>(raw));
    if (FAILED(result.interface_again)) return;
    ComPtr<IUnknown> canonical_again;
    const auto roundtrip_identity = roundtrip.As(&canonical_again);
    result.identity_again = interface_result(roundtrip_identity, canonical_again.Get());
    if (FAILED(result.identity_again)) return;
    result.canonical_identity = canonical.Get() == canonical_again.Get();
    if (result.canonical_identity) inspect_binding(candidate.Get(), result);
}
} // namespace

bool WorkspaceAcquisition::acquired() const {
    return registration && pinned_files && released && SUCCEEDED(apartment_init) && apartment_read == S_OK &&
        apartment == APTTYPE_MTA && activation == S_OK && service == S_OK && identity == S_OK &&
        interface_again == S_OK && identity_again == S_OK && canonical_identity;
}

bool workspace_acquisition_build(const qualification::Build& build) { return build == g16; }

void inspect_workspace_acquisition_files(WorkspaceAcquisition& result) {
    wchar_t windows[MAX_PATH]{}, system[MAX_PATH]{};
    const auto win_length = GetWindowsDirectoryW(windows, MAX_PATH);
    const auto sys_length = GetSystemDirectoryW(system, MAX_PATH);
    if (!win_length || win_length >= MAX_PATH || !sys_length || sys_length >= MAX_PATH) return;
    const std::wstring system_root = std::wstring(system) + L"\\";
    const auto proxy = system_root + L"ActXPrxy.dll";
    constexpr auto appid = L"AppID\\{316CDED5-E4AE-4B15-9113-7055D84DCC97}";
    result.registration =
        registry_string(L"CLSID\\{C2F03A33-21F5-47FA-B4BB-156362A2F239}", L"AppID",
                        L"{316CDED5-E4AE-4B15-9113-7055D84DCC97}") &&
        absent_key(L"CLSID\\{C2F03A33-21F5-47FA-B4BB-156362A2F239}\\TreatAs") &&
        absent_key(L"CLSID\\{C2F03A33-21F5-47FA-B4BB-156362A2F239}\\AutoTreatAs") &&
        absent_key(L"CLSID\\{C2F03A33-21F5-47FA-B4BB-156362A2F239}\\LocalServer32") &&
        absent_key(L"CLSID\\{C2F03A33-21F5-47FA-B4BB-156362A2F239}\\Elevation") &&
        registry_string(appid, L"RunAs", L"Interactive User") && absent_value(appid, L"LocalService") &&
        absent_value(appid, L"RemoteServerName") &&
        registry_string(L"Interface\\{53F5CA0B-158F-4124-900C-057158060B27}\\ProxyStubClsid32", nullptr,
                        L"{C90250F3-4D7D-4991-9B69-A5C5BC1C2AE6}") &&
        registry_string(L"CLSID\\{C90250F3-4D7D-4991-9B69-A5C5BC1C2AE6}\\InprocServer32", nullptr, proxy.c_str()) &&
        registry_string(L"CLSID\\{C90250F3-4D7D-4991-9B69-A5C5BC1C2AE6}\\InprocServer32", L"ThreadingModel", L"Both");
    if (!result.registration) return;
    result.pinned_files =
        pinned_file(std::wstring(windows) + L"\\explorer.exe", "d01d48a0fa6fa89fa408b1927eee1c3793ecf75b13e2c35c4dc2e5fa043ac3d5") &&
        pinned_file(system_root + L"shell32.dll", "896f4aeb5b662316c27d1cbbe11af16fd9d7cbb8b0c92047dd90e9f20e986ce3") &&
        pinned_file(system_root + L"twinui.pcshell.dll", "9f86cdea28fab3ab287ebc93ea70f4e9bfffe44095b14fc29e973e48f857c00e") &&
        pinned_file(proxy, "415c82979d6ba18cfc2b253c76ebdfee118d53ec92f06974a902201741aacd97");
}

void acquire_workspace_candidate(WorkspaceAcquisition& result) {
    if (!result.registration || !result.pinned_files) return;
    result.apartment_init = CoInitializeEx(nullptr, COINIT_MULTITHREADED | COINIT_DISABLE_OLE1DDE);
    if (FAILED(result.apartment_init)) return;
    struct Apartment { ~Apartment() { CoUninitialize(); } };
    {
        const Apartment apartment;
        probe(result);
    }
    result.released = true;
}

void report_workspace_acquisition(const WorkspaceAcquisition& r, std::ostream& out) {
    out << "registration=" << r.registration << " pinned_files=" << r.pinned_files << " clsctx=0x" << std::hex
        << activation_context << " init=0x" << static_cast<DWORD>(r.apartment_init)
        << " apartment_read=0x" << static_cast<DWORD>(r.apartment_read)
        << " apartment=0x" << r.apartment << " qualifier=0x" << r.apartment_qualifier
        << " activation=0x" << static_cast<DWORD>(r.activation)
        << " service=0x" << static_cast<DWORD>(r.service)
        << " identity=0x" << static_cast<DWORD>(r.identity)
        << " interface_again=0x" << static_cast<DWORD>(r.interface_again)
        << " identity_again=0x" << static_cast<DWORD>(r.identity_again)
        << " provider_blanket=0x" << static_cast<DWORD>(r.provider_blanket)
        << " provider_authn_level=0x" << r.provider_authn_level
        << " service_blanket=0x" << static_cast<DWORD>(r.service_blanket)
        << " service_authn_level=0x" << r.service_authn_level
        << " rpc_options=0x" << static_cast<DWORD>(r.rpc_options)
        << " locality_read=0x" << static_cast<DWORD>(r.locality_read)
        << " locality=0x" << r.locality << std::dec
        << " canonical_identity=" << r.canonical_identity << " client_proxy=" << r.client_proxy
        << " released=" << r.released << " acquired=" << r.acquired()
        << " server_process=unattributed\n";
}

#ifdef GWIN_ACTIVATION_TEST
bool check_workspace_acquisition_policy() {
    const auto marker = 1;
    WorkspaceAcquisition no_acquisition;
    acquire_workspace_candidate(no_acquisition);
    auto different = g16;
    ++different.update;
    const bool wrong_update = workspace_acquisition_build(different);
    different = g16;
    ++different.shell_versions[1];
    return workspace_acquisition_build(g16) && !wrong_update && !workspace_acquisition_build(different) &&
        interface_result(S_OK, &marker) == S_OK && interface_result(S_OK, nullptr) == E_POINTER &&
        interface_result(E_NOINTERFACE, nullptr) == E_NOINTERFACE &&
        interface_result(S_FALSE, &marker) == E_UNEXPECTED && !no_acquisition.acquired() &&
        no_acquisition.apartment_init == E_PENDING;
}
#endif
} // namespace gwin::windows

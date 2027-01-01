#include "workspace_com_acquisition.hpp"
#include "observation.hpp"

#include <bcrypt.h>
#include <objidl.h>
#include <objectarray.h>
#include <servprov.h>
#include <wrl/client.h>
#include <cstring>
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

ComPtr<IUnknown> probe(WorkspaceAcquisition& result) {
    APTTYPE type{APTTYPE_CURRENT};
    APTTYPEQUALIFIER qualifier{};
    result.apartment_read = CoGetApartmentType(&type, &qualifier);
    if (result.apartment_read != S_OK) return {};
    result.apartment = static_cast<DWORD>(type);
    result.apartment_qualifier = static_cast<DWORD>(qualifier);
    if (type != APTTYPE_MTA) return {};
    ComPtr<IServiceProvider> provider;
    const auto activation = CoCreateInstance(immersive_shell, nullptr, activation_context, IID_PPV_ARGS(provider.GetAddressOf()));
    result.activation = interface_result(activation, provider.Get());
    if (FAILED(result.activation)) return {};
    result.provider_blanket = CoQueryProxyBlanket(provider.Get(), nullptr, nullptr, nullptr,
                                                  &result.provider_authn_level, nullptr, nullptr, nullptr);

    // D299 and the shared acquisition path use only IUnknown on the candidate.
    void* raw{};
    const auto service = provider->QueryService(desktop_service, desktop_interface, &raw);
    result.service = interface_result(service, raw);
    ComPtr<IUnknown> candidate;
    if (SUCCEEDED(service)) candidate.Attach(static_cast<IUnknown*>(raw));
    if (FAILED(result.service)) return {};
    ComPtr<IUnknown> canonical;
    const auto identity = candidate.As(&canonical);
    result.identity = interface_result(identity, canonical.Get());
    if (FAILED(result.identity)) return {};
    raw = nullptr;
    const auto again = canonical->QueryInterface(desktop_interface, &raw);
    result.interface_again = interface_result(again, raw);
    ComPtr<IUnknown> roundtrip;
    if (SUCCEEDED(again)) roundtrip.Attach(static_cast<IUnknown*>(raw));
    if (FAILED(result.interface_again)) return {};
    ComPtr<IUnknown> canonical_again;
    const auto roundtrip_identity = roundtrip.As(&canonical_again);
    result.identity_again = interface_result(roundtrip_identity, canonical_again.Get());
    if (FAILED(result.identity_again)) return {};
    result.canonical_identity = canonical.Get() == canonical_again.Get();
    if (result.canonical_identity) inspect_binding(candidate.Get(), result);
    return candidate;
}

#if defined(GWIN_D301_TOPOLOGY_PILOT) || defined(GWIN_ACTIVATION_TEST)
bool consistent(const qualification::Snapshot& first, const qualification::Snapshot& second, qualification::Stamp stamp) {
    return qualification::valid_snapshot(first, stamp, true) && qualification::valid_snapshot(second, stamp, true) &&
        first.count == second.count && first.current == second.current &&
        std::equal(first.order.begin(), first.order.begin() + first.count, second.order.begin());
}
#endif

#ifdef GWIN_D301_TOPOLOGY_PILOT
// Exact G16 ABI, independently reproduced for D301. Private placeholders are
// inaccessible and represent intervening slots only.
struct DesktopInterface : IUnknown {
private:
    virtual void STDMETHODCALLTYPE slot3() = 0;
public:
    virtual HRESULT STDMETHODCALLTYPE GetID(GUID*) = 0;
};
struct DesktopManagerInterface : IUnknown {
private:
    virtual void STDMETHODCALLTYPE slot3() = 0;
    virtual void STDMETHODCALLTYPE slot4() = 0;
    virtual void STDMETHODCALLTYPE slot5() = 0;
public:
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(DesktopInterface**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray**) = 0;
};
constexpr GUID virtual_desktop{0x3f07f4be, 0xb107, 0x441a, {0xaf, 0x0f, 0x39, 0xd8, 0x25, 0x29, 0x07, 0x2c}};

bool desktop_id(DesktopInterface* desktop, qualification::Desktop& result) {
    GUID id{};
    if (desktop->GetID(&id) != S_OK) return false;
    static_assert(sizeof(result) == sizeof(id));
    std::memcpy(result.data(), &id, sizeof(id));
    return result != qualification::Desktop{};
}

bool take_snapshot(DesktopManagerInterface* manager, qualification::Snapshot& snapshot) {
    DesktopInterface* raw_current{};
    const auto active = manager->GetCurrentDesktop(&raw_current);
    ComPtr<DesktopInterface> current;
    if (SUCCEEDED(active)) current.Attach(raw_current);
    if (interface_result(active, current.Get()) != S_OK || !desktop_id(current.Get(), snapshot.current))
        return false;
    IObjectArray* raw_collection{};
    const auto desktops = manager->GetDesktops(&raw_collection);
    ComPtr<IObjectArray> collection;
    if (SUCCEEDED(desktops)) collection.Attach(raw_collection);
    if (interface_result(desktops, collection.Get()) != S_OK) return false;
    UINT count{};
    if (collection->GetCount(&count) != S_OK || !count || count > snapshot.order.size()) return false;
    snapshot.count = count;
    for (UINT index = 0; index < count; ++index) {
        void* raw{};
        const auto item = collection->GetAt(index, virtual_desktop, &raw);
        ComPtr<DesktopInterface> desktop;
        if (SUCCEEDED(item)) desktop.Attach(static_cast<DesktopInterface*>(raw));
        if (interface_result(item, desktop.Get()) != S_OK || !desktop_id(desktop.Get(), snapshot.order[index]))
            return false;
    }
    return true;
}

bool topology_query(IUnknown* candidate, const WorkspaceAcquisition& result, qualification::Snapshot& snapshot) {
    if (!candidate || !result.canonical_identity || !result.client_proxy || result.service_blanket != S_OK ||
        result.provider_blanket != S_OK || result.provider_authn_level != RPC_C_AUTHN_LEVEL_PKT_PRIVACY ||
        result.service_authn_level != RPC_C_AUTHN_LEVEL_PKT_PRIVACY || result.locality_read != S_OK ||
        result.locality != SERVER_LOCALITY_MACHINE_LOCAL || !readable_session()) return false;
    // QueryService acquired this exact IID. Its pointer retains the validated
    // interface vtable when stored as IUnknown, without an extra COM call.
    auto* manager = static_cast<DesktopManagerInterface*>(candidate);
    qualification::Snapshot confirm{};
    confirm.stamp = snapshot.stamp;
    return take_snapshot(manager, snapshot) && qualification::valid_snapshot(snapshot, snapshot.stamp, true) &&
        readable_session() && take_snapshot(manager, confirm) &&
        consistent(snapshot, confirm, snapshot.stamp);
}
#endif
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

bool workspace_topology_contract(const qualification::Build& build) {
#ifdef GWIN_D301_TOPOLOGY_PILOT
    // The D301 registry consists of this single build and the three audited slots above.
    return workspace_acquisition_build(build);
#else
    (void)build;
    return false;
#endif
}

bool workspace_topology_proxies() {
#ifdef GWIN_D301_TOPOLOGY_PILOT
    wchar_t system[MAX_PATH]{};
    const auto length = GetSystemDirectoryW(system, MAX_PATH);
    if (!length || length >= MAX_PATH) return false;
    const auto proxy = std::wstring(system) + L"\\OneCoreCommonProxyStub.dll";
    constexpr auto inproc = L"CLSID\\{A6FF50C0-56C0-71CA-5732-BED303A59628}\\InprocServer32";
    return registry_string(L"Interface\\{3F07F4BE-B107-441A-AF0F-39D82529072C}\\ProxyStubClsid32", nullptr,
                           L"{C90250F3-4D7D-4991-9B69-A5C5BC1C2AE6}") &&
        registry_string(L"Interface\\{92CA9DCD-5622-4BBA-A805-5E9F541BD8C9}\\ProxyStubClsid32", nullptr,
                        L"{A6FF50C0-56C0-71CA-5732-BED303A59628}") &&
        registry_string(inproc, nullptr, proxy.c_str()) && registry_string(inproc, L"ThreadingModel", L"Both") &&
        pinned_file(proxy, "ffd8477bb865f172fbcd01cd2c320600e470763a29c65f9f0623a635e2da1361");
#else
    return false;
#endif
}

bool read_workspace_topology(WorkspaceAcquisition& result, qualification::Snapshot& snapshot) {
#ifdef GWIN_D301_TOPOLOGY_PILOT
    if (!result.registration || !result.pinned_files) return false;
    result.apartment_init = CoInitializeEx(nullptr, COINIT_MULTITHREADED | COINIT_DISABLE_OLE1DDE);
    if (FAILED(result.apartment_init)) return false;
    bool consistent_read{};
    {
        struct Apartment { ~Apartment() { CoUninitialize(); } };
        const Apartment apartment;
        const auto candidate = probe(result);
        consistent_read = topology_query(candidate.Get(), result, snapshot);
    }
    result.released = true;
    return consistent_read && result.acquired();
#else
    (void)result;
    (void)snapshot;
    return false;
#endif
}

std::string report_workspace_topology(const qualification::Snapshot& snapshot) {
    if (!qualification::valid_snapshot(snapshot, snapshot.stamp, true)) return {};
    BCRYPT_ALG_HANDLE algorithm{};
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0) return {};
    const std::unique_ptr<void, decltype([](void* a) { BCryptCloseAlgorithmProvider(a, 0); })> provider(algorithm);
    std::string result = "valid=1 desktop_count=" + std::to_string(snapshot.count) + '\n';
    constexpr std::string_view hex = "0123456789abcdef";
    for (std::uint32_t i = 0; i < snapshot.count; ++i) {
        const auto& desktop = snapshot.order[i];
        // The Explorer instance scopes pseudonyms to the session under test.
        std::array<std::uint64_t, 4> input{0x47333031544f504f, snapshot.stamp.shell_creation, desktop[0], desktop[1]};
        std::array<UCHAR, 32> digest{};
        if (BCryptHash(algorithm, nullptr, 0, reinterpret_cast<PUCHAR>(input.data()), sizeof(input),
                       digest.data(), static_cast<ULONG>(digest.size())) < 0) return {};
        result += "position=" + std::to_string(i + 1) + " desktop=";
        for (const auto byte : digest) {
            result += hex[byte >> 4];
            result += hex[byte & 15];
        }
        result += desktop == snapshot.current ? " active=1\n" : " active=0\n";
    }
    return result;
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

bool check_workspace_topology_policy() {
    const qualification::Stamp stamp{1, 1, 1, 1};
    qualification::Snapshot first{};
    first.stamp = stamp;
    first.count = 2;
    first.order[0] = {1, 0};
    first.order[1] = {2, 0};
    first.current = first.order[1];
    const auto report = report_workspace_topology(first);
    if (!consistent(first, first, stamp) || report.find("valid=1 desktop_count=2\n") != 0 ||
        report.find(" active=1\n") == std::string::npos || report.find(" active=0\n") == std::string::npos)
        return false;
    auto changed = first;
    std::swap(changed.order[0], changed.order[1]);
    if (consistent(first, changed, stamp)) return false;
    changed = first;
    changed.current = changed.order[0];
    if (consistent(first, changed, stamp)) return false;
    changed = first;
    changed.order[1] = changed.order[0];
    if (consistent(first, changed, stamp) || !report_workspace_topology(changed).empty()) return false;
    changed = first;
    changed.count = 0;
    if (consistent(first, changed, stamp) || !report_workspace_topology(changed).empty()) return false;
    auto incompatible = g16;
    ++incompatible.update;
    WorkspaceAcquisition unadmitted;
    return !workspace_topology_contract(incompatible) && !read_workspace_topology(unadmitted, first) &&
        unadmitted.apartment_init == E_PENDING;
}
#endif
} // namespace gwin::windows

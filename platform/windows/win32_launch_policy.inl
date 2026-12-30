using Microsoft::WRL::ComPtr;

std::optional<std::filesystem::path> installed_path(const launch::Profile& profile) {
    PWSTR raw{};
    if (FAILED(SHGetKnownFolderPath(profile.x86 ? FOLDERID_ProgramFilesX86 : FOLDERID_ProgramFilesX64,
                                  KF_FLAG_DEFAULT, nullptr, &raw))) return {};
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> root(raw, CoTaskMemFree);
    const auto directory = std::filesystem::path(root.get()) / profile.directory;
    const auto uninstaller = std::wstring(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\") + profile.record;
    const auto value = [&](REGSAM view) {
        wchar_t record[MAX_PATH]{}, publisher[64]{};
        DWORD path_bytes = sizeof(record), publisher_bytes = sizeof(publisher);
        return RegGetValueW(HKEY_LOCAL_MACHINE, uninstaller.c_str(), L"InstallLocation", RRF_RT_REG_SZ | view,
                            nullptr, record, &path_bytes) == ERROR_SUCCESS &&
            RegGetValueW(HKEY_LOCAL_MACHINE, uninstaller.c_str(), L"Publisher", RRF_RT_REG_SZ | view,
                         nullptr, publisher, &publisher_bytes) == ERROR_SUCCESS &&
            std::wstring_view(publisher) == L"Microsoft Corporation" &&
            (same_path(record, directory.native()) || same_path(record, directory.native() + L"\\"));
    };
    if (profile.provenance == launch::Provenance::office) {
        const auto office_root = std::filesystem::path(root.get()) / profile.record;
        if (directory != office_root / L"root" / L"Office16" ||
            !registry_path(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Office\\ClickToRun\\Configuration",
                           L"InstallationPath", office_root.native())) return {};
        SetLastError(ERROR_SUCCESS);
        if (GetEnvironmentVariableW(L"OFFICE_WINAPPSDK_RUNTIME_DIR", nullptr, 0) ||
            GetLastError() != ERROR_ENVVAR_NOT_FOUND) return {};
    } else if (!value(RRF_SUBKEY_WOW6464KEY) && !value(RRF_SUBKEY_WOW6432KEY)) return {};
    const auto path = directory / profile.filename;
    const auto app_path = std::wstring(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\") + profile.filename;
    if (!key_absent(HKEY_CURRENT_USER, app_path.c_str()) ||
        (profile.provenance != launch::Provenance::uninstall &&
         (!registry_path(HKEY_LOCAL_MACHINE, app_path.c_str(), nullptr, path.native()) ||
          (!registry_path(HKEY_LOCAL_MACHINE, app_path.c_str(), L"Path", directory.native()) &&
           !registry_path(HKEY_LOCAL_MACHINE, app_path.c_str(), L"Path", directory.native() + L"\\")))))
        return {};
    if (!path.is_absolute() || path.native().length() >= MAX_PATH || path.native()[1] != L':' ||
        GetDriveTypeW(path.root_path().c_str()) != DRIVE_FIXED) return {};
    return path;
}

bool protected_by_acl(HANDLE object, DWORD mutation) {
    PSECURITY_DESCRIPTOR raw{};
    if (GetSecurityInfo(object, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION |
                        DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr, &raw) != ERROR_SUCCESS)
        return false;
    const std::unique_ptr<void, decltype(&LocalFree)> descriptor(raw, LocalFree);
    HANDLE primary{}, impersonation{};
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, &primary)) return false;
    const Handle token(primary);
    if (!DuplicateToken(primary, SecurityImpersonation, &impersonation)) return false;
    const Handle identity(impersonation);
    GENERIC_MAPPING mapping{FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS};
    alignas(PRIVILEGE_SET) BYTE privileges[512]{};
    DWORD size = sizeof(privileges), granted{};
    BOOL access{};
    return AccessCheck(descriptor.get(), identity.get(), MAXIMUM_ALLOWED, &mapping,
                       reinterpret_cast<PRIVILEGE_SET*>(privileges), &size, &granted, &access) &&
        access && !(granted & (mutation | DELETE | WRITE_DAC | WRITE_OWNER));
}

bool microsoft_root(PCCERT_CONTEXT cert, launch::PublisherRoot expected) {
    if (!cert) return false;
    std::array<BYTE, 32> digest{};
    DWORD count = static_cast<DWORD>(digest.size());
    if (!CryptHashCertificate2(BCRYPT_SHA256_ALGORITHM, 0, nullptr, cert->pbCertEncoded, cert->cbCertEncoded,
                               digest.data(), &count) || count != digest.size()) return false;
    const std::string_view root = expected == launch::PublisherRoot::microsoft2010 ?
        "df545bf919a2439c36983b54cdfc903dfa4f37d3996d8d84b4c31eec6f3c163e" :
        "847df6a78497943f27fc72eb93f9a637320a02b561d0a91b09e87a7807ed7c61";
    constexpr std::string_view hex = "0123456789abcdef";
    for (std::size_t i = 0; i < digest.size(); ++i)
        if (hex[digest[i] >> 4] != root[2 * i] || hex[digest[i] & 15] != root[2 * i + 1]) return false;
    return true;
}

bool trusted_microsoft(HANDLE executable, const std::wstring& path, launch::PublisherRoot expected) {
    WINTRUST_FILE_INFO file{sizeof(file), path.c_str(), executable, nullptr};
    WINTRUST_DATA data{};
    data.cbStruct = sizeof(data);
    data.dwUIChoice = WTD_UI_NONE;
    data.dwUnionChoice = WTD_CHOICE_FILE;
    data.pFile = &file;
    data.dwStateAction = WTD_STATEACTION_VERIFY;
    data.dwProvFlags = WTD_CACHE_ONLY_URL_RETRIEVAL | WTD_REVOCATION_CHECK_NONE;
    GUID action = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    const auto status = WinVerifyTrust(nullptr, &action, &data);
    bool trusted{};
    if (status == ERROR_SUCCESS) {
        const auto module = GetModuleHandleW(L"wintrust.dll");
        const auto provider = reinterpret_cast<decltype(&WTHelperProvDataFromStateData)>(
            GetProcAddress(module, "WTHelperProvDataFromStateData"));
        const auto signer = reinterpret_cast<decltype(&WTHelperGetProvSignerFromChain)>(
            GetProcAddress(module, "WTHelperGetProvSignerFromChain"));
        const auto state = provider ? provider(data.hWVTStateData) : nullptr;
        const auto leaf = state && signer ? signer(state, 0, FALSE, 0) : nullptr;
        if (leaf && leaf->csCertChain && leaf->pasCertChain && leaf->pasCertChain->pCert) {
            const auto cert = leaf->pasCertChain->pCert;
            wchar_t org[128]{}, name[128]{};
            char organization[] = szOID_ORGANIZATION_NAME, common[] = szOID_COMMON_NAME;
            trusted = CertGetNameStringW(cert, CERT_NAME_ATTR_TYPE, 0, organization, org, ARRAYSIZE(org)) > 1 &&
                CertGetNameStringW(cert, CERT_NAME_ATTR_TYPE, 0, common, name, ARRAYSIZE(name)) > 1 &&
                std::wstring_view(org) == L"Microsoft Corporation" &&
                std::wstring_view(name) == L"Microsoft Corporation" &&
                microsoft_root(leaf->pasCertChain[leaf->csCertChain - 1].pCert, expected);
        }
    }
    data.dwStateAction = WTD_STATEACTION_CLOSE;
    WinVerifyTrust(nullptr, &action, &data);
    return trusted;
}

bool standard_manifest(const std::wstring& path) {
    const auto sidecar = path + L".manifest";
    if (GetFileAttributesW(sidecar.c_str()) != INVALID_FILE_ATTRIBUTES || !absent(GetLastError())) return false;
    const std::unique_ptr<std::remove_pointer_t<HMODULE>, decltype(&FreeLibrary)> image(
        LoadLibraryExW(path.c_str(), nullptr, LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE),
        FreeLibrary);
    if (!image) return false;
    const auto resource = FindResourceW(image.get(), MAKEINTRESOURCEW(1), RT_MANIFEST);
    const auto bytes = resource ? SizeofResource(image.get(), resource) : 0;
    if (!bytes || bytes > 262144) return false;
    const auto data = LockResource(LoadResource(image.get(), resource));
    ComPtr<IStream> stream;
    stream.Attach(data ? SHCreateMemStream(static_cast<const BYTE*>(data), bytes) : nullptr);
    ComPtr<IXmlReader> reader;
    if (!stream || FAILED(CreateXmlReader(__uuidof(IXmlReader), reinterpret_cast<void**>(reader.GetAddressOf()), nullptr)) ||
        FAILED(reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit)) ||
        FAILED(reader->SetInput(stream.Get()))) return false;
    XmlNodeType node{};
    bool found{};
    HRESULT status{};
    while ((status = reader->Read(&node)) == S_OK) {
        const wchar_t* name{};
        if (node != XmlNodeType_Element || FAILED(reader->GetLocalName(&name, nullptr)) ||
            std::wstring_view(name) != L"requestedExecutionLevel") continue;
        const wchar_t* ns{};
        if (found || FAILED(reader->GetNamespaceUri(&ns, nullptr)) ||
            std::wstring_view(ns) != L"urn:schemas-microsoft-com:asm.v3") return false;
        const wchar_t* value{};
        if (reader->MoveToAttributeByName(L"level", nullptr) != S_OK ||
            FAILED(reader->GetValue(&value, nullptr)) || std::wstring_view(value) != L"asInvoker" ||
            reader->MoveToAttributeByName(L"uiAccess", nullptr) != S_OK ||
            FAILED(reader->GetValue(&value, nullptr)) || std::wstring_view(value) != L"false" ||
            FAILED(reader->MoveToElement())) return false;
        found = true;
    }
    return status == S_FALSE && found;
}

bool product_metadata(const std::wstring& path, const launch::Profile& profile) {
    const auto size = GetFileVersionInfoSizeW(path.c_str(), nullptr);
    if (!size || size > 65536) return false;
    std::vector<BYTE> blob(size);
    void* raw{};
    UINT bytes{};
    struct Language { WORD id, code; };
    if (!GetFileVersionInfoW(path.c_str(), 0, size, blob.data()) ||
        !VerQueryValueW(blob.data(), L"\\VarFileInfo\\Translation", &raw, &bytes) || bytes < sizeof(Language))
        return false;
    const auto translation = *static_cast<const Language*>(raw);
    const auto matches = [&](const wchar_t* field, std::wstring_view expected) {
        wchar_t key[80]{};
        swprintf_s(key, L"\\StringFileInfo\\%04x%04x\\%ls", translation.id, translation.code, field);
        void* value{};
        UINT length{};
        return VerQueryValueW(blob.data(), key, &value, &length) && length &&
            same_path(std::wstring_view(static_cast<const wchar_t*>(value), length - 1), expected);
    };
    return matches(L"OriginalFilename", profile.original) && matches(L"ProductName", profile.product);
}

bool validate_win32(const launch::Profile& profile, const std::wstring& path, HANDLE file, HANDLE directory, bool deep) {
    const auto registered = installed_path(profile);
    if (!registered || !same_path(path, registered->native()) ||
        !direct_executable(path, profile.provenance == launch::Provenance::office) ||
        !protected_by_acl(directory, FILE_ADD_FILE | FILE_ADD_SUBDIRECTORY | FILE_DELETE_CHILD) ||
        !protected_by_acl(file, FILE_WRITE_DATA | FILE_APPEND_DATA | FILE_WRITE_ATTRIBUTES)) return false;
    return !deep || (trusted_microsoft(file, path, profile.publisher_root) && product_metadata(path, profile) &&
                     standard_manifest(path));
}

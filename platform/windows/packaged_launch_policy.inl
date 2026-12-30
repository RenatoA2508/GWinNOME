struct PackagedProfile {
    launch::Target kind;
    const wchar_t* family;
    const wchar_t* aumid;
};

constexpr std::array packaged_profiles{
    PackagedProfile{launch::Target::notepad, L"Microsoft.WindowsNotepad_8wekyb3d8bbwe",
                    L"Microsoft.WindowsNotepad_8wekyb3d8bbwe!App"},
    PackagedProfile{launch::Target::calculator, L"Microsoft.WindowsCalculator_8wekyb3d8bbwe",
                    L"Microsoft.WindowsCalculator_8wekyb3d8bbwe!App"},
    PackagedProfile{launch::Target::paint, L"Microsoft.Paint_8wekyb3d8bbwe", L"Microsoft.Paint_8wekyb3d8bbwe!App"},
};

struct PackagedDestination {
    const PackagedProfile* profile;
    std::wstring full_name;
};

bool uses_packages(LaunchMode mode) {
    return mode == LaunchMode::integrated
#ifdef GWIN_ACTIVATION_TEST
        || mode == LaunchMode::package_check || mode == LaunchMode::package_stale ||
           mode == LaunchMode::package_slow || mode == LaunchMode::package_pilot
#endif
        ;
}

ComPtr<IApplicationActivationManager> activation_manager() {
    ComPtr<IApplicationActivationManager> manager;
    CoCreateInstance(CLSID_ApplicationActivationManager, nullptr, CLSCTX_LOCAL_SERVER,
                     IID_PPV_ARGS(manager.GetAddressOf()));
    return manager;
}

bool declared_application(const std::wstring& full_name, std::wstring_view aumid) {
    PACKAGE_INFO_REFERENCE reference{};
    if (OpenPackageInfoByFullName(full_name.c_str(), 0, &reference) != ERROR_SUCCESS) return false;
    struct PackageInfo {
        PACKAGE_INFO_REFERENCE value;
        ~PackageInfo() { ClosePackageInfo(value); }
    } scope{reference};
    UINT32 size{}, count{};
    if (GetPackageApplicationIds(reference, &size, nullptr, &count) != ERROR_INSUFFICIENT_BUFFER ||
        !size || size > 65536) return false;
    std::vector<BYTE> buffer(size);
    if (GetPackageApplicationIds(reference, &size, buffer.data(), &count) != ERROR_SUCCESS ||
        count > size / sizeof(PCWSTR)) return false;
    const auto ids = std::span(reinterpret_cast<PCWSTR const*>(buffer.data()), count);
    return std::ranges::any_of(ids, [&](PCWSTR id) { return id && std::wstring_view(id) == aumid; });
}

std::optional<PackagedDestination> resolve_package(const PackagedProfile& profile) {
    UINT32 count{}, length{};
    if (GetPackagesByPackageFamily(profile.family, &count, nullptr, &length, nullptr) != ERROR_INSUFFICIENT_BUFFER ||
        count != 1 || !length || length > PACKAGE_FULL_NAME_MAX_LENGTH + 1) return {};
    wchar_t name[PACKAGE_FULL_NAME_MAX_LENGTH + 1]{};
    PWSTR full{};
    if (GetPackagesByPackageFamily(profile.family, &count, &full, &length, name) != ERROR_SUCCESS ||
        count != 1 || !full || !*full) return {};

    try {
        using winrt::Windows::ApplicationModel::PackageSignatureKind;
        const winrt::Windows::Management::Deployment::PackageManager manager;
        const auto package = manager.FindPackageForUser(L"", full);
        if (!package || !package.Status().VerifyIsOK() || package.IsDevelopmentMode() || package.IsFramework() ||
            package.IsResourcePackage() || package.IsBundle()) return {};
        const auto signature = package.SignatureKind();
        const auto id = package.Id();
        if ((signature != PackageSignatureKind::Store && signature != PackageSignatureKind::System) ||
            id.FamilyName() != profile.family || id.FullName() != full ||
            id.Publisher() != L"CN=Microsoft Corporation, O=Microsoft Corporation, L=Redmond, S=Washington, C=US" ||
            !declared_application(full, profile.aumid)) return {};
        return PackagedDestination{&profile, full};
    } catch (const winrt::hresult_error&) {
        return {};
    }
}

bool current_package(const PackagedDestination& target) {
    const auto current = resolve_package(*target.profile);
    return current && current->full_name == target.full_name;
}

enum class PackageProcess { unknown, created, existing };

PackageProcess correlate_package_process(HANDLE process, const PackagedDestination& target, FILETIME dispatch) {
    wchar_t name[PACKAGE_FULL_NAME_MAX_LENGTH + 1]{};
    wchar_t aumid[APPLICATION_USER_MODEL_ID_MAX_LENGTH + 1]{};
    UINT32 name_length = ARRAYSIZE(name), aumid_length = ARRAYSIZE(aumid);
    FILETIME created{}, exited{}, kernel{}, user{};
    if (GetPackageFullName(process, &name_length, name) != ERROR_SUCCESS || target.full_name != name ||
        GetApplicationUserModelId(process, &aumid_length, aumid) != ERROR_SUCCESS ||
        std::wstring_view(aumid) != target.profile->aumid ||
        !GetProcessTimes(process, &created, &exited, &kernel, &user)) return PackageProcess::unknown;
    return CompareFileTime(&created, &dispatch) >= 0 ? PackageProcess::created : PackageProcess::existing;
}

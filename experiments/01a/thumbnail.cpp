#include "native.hpp"

namespace preview {

Error Thumbnail::attach(Source source) {
    const auto start = Clock::now();
    HTHUMBNAIL registered{};
    HRESULT hr = DwmRegisterThumbnail(destination_, reinterpret_cast<HWND>(source), &registered);
    last_register_us = elapsed_us(start);
    register_us_total += last_register_us;
    if (FAILED(hr)) { ++failed_register; return {L"DwmRegisterThumbnail", static_cast<DWORD>(hr)}; }
    handle_ = registered;
    ++registrations;
    return {};
}

Error Thumbnail::place(Box area) {
    SIZE size{};
    HRESULT hr = DwmQueryThumbnailSourceSize(handle_, &size);
    last_source_size = {static_cast<int>(size.cx), static_cast<int>(size.cy)};
    last_destination = {};
    if (FAILED(hr)) { ++failed_update; return {L"DwmQueryThumbnailSourceSize", static_cast<DWORD>(hr)}; }
    const Box box = fit(last_source_size, area);
    if (!box.width || !box.height) { ++failed_update; return {L"Empty DWM source size", ERROR_INVALID_DATA}; }

    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY;
    props.rcDestination = {box.x, box.y, box.x + box.width, box.y + box.height};
    props.fVisible = TRUE;
    props.opacity = 255;
    const auto start = Clock::now();
    hr = DwmUpdateThumbnailProperties(handle_, &props);
    last_update_us = elapsed_us(start);
    update_us_total += last_update_us;
    ++updates;
    if (FAILED(hr)) ++failed_update;
    else last_destination = box;
    return FAILED(hr) ? Error{L"DwmUpdateThumbnailProperties", static_cast<DWORD>(hr)} : Error{};
}

Error Thumbnail::release() {
    if (!handle_) return {};
    HRESULT hr = DwmUnregisterThumbnail(handle_);
    if (hr == E_INVALIDARG) {
        // This non-null handle was registered by this process. DWM no longer
        // recognizes it, e.g. when a source disappears during teardown.
        debug_error({L"DwmUnregisterThumbnail", static_cast<DWORD>(hr)});
        ++invalidated;
    } else if (FAILED(hr)) {
        ++failed_release;
        pending_release = true;
        return {L"DwmUnregisterThumbnail", static_cast<DWORD>(hr)};
    } else {
        ++releases;
    }
    pending_release = false;
    handle_ = nullptr;
    return {};
}

} // namespace preview

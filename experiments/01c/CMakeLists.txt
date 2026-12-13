if(MSVC)
    add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:/W4;/permissive-;/utf-8;/EHsc>")
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(input_policy STATIC gestures.cpp)
if(WIN32)
    enable_language(RC)
    add_compile_definitions(UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
    add_library(input_windows STATIC hotkeys.cpp touchpad.cpp)
    target_link_libraries(input_windows PUBLIC input_policy user32)
    option(GWIN_ENABLE_TOUCHPAD "Check SDK projection and contract for 01C" ON)
    if(GWIN_ENABLE_TOUCHPAD AND MSVC)
        get_filename_component(kits "[HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots;KitsRoot10]" ABSOLUTE)
        set(sdk "${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")
        if(NOT sdk)
            string(REGEX REPLACE "[/\\\\]+$" "" sdk "$ENV{WindowsSDKVersion}")
        endif()
        set(metadata "${kits}/UnionMetadata/${sdk}/Windows.winmd")
        if(EXISTS "${metadata}")
            file(STRINGS "${metadata}" types REGEX "^(PhysicalGestureRecognizer|TouchpadGesturesController|TouchpadGlobalGestureKinds)$")
            if("PhysicalGestureRecognizer" IN_LIST types AND "TouchpadGesturesController" IN_LIST types
               AND "TouchpadGlobalGestureKinds" IN_LIST types)
                include(CheckCXXSourceCompiles)
                check_cxx_source_compiles("
                    #include <windows.h>
                    #include <winrt/Windows.Foundation.Collections.h>
                    #include <winrt/Windows.Foundation.Metadata.h>
                    #include <winrt/Windows.UI.Core.h>
                    #include <winrt/Windows.UI.Input.h>
                    using namespace winrt::Windows::UI::Input;
                    int main() {
                        TOUCHPAD_PARAMETERS_V1 info{};
                        static_assert(sizeof(PhysicalGestureRecognizer) && sizeof(TouchpadGesturesController));
                        (void)TouchpadGlobalGestureKinds::ThreeFingerManipulations;
                        return info.touchpadActive;
                    }" GWIN_HAS_PROJECTION)
                if(GWIN_HAS_PROJECTION)
                    target_compile_definitions(input_windows PRIVATE GWIN_TOUCHPAD)
                    target_link_libraries(input_windows PRIVATE windowsapp)
                    message(STATUS "01C: Precision Touchpad projection enabled (${sdk})")
                endif()
            endif()
        endif()
    endif()
    add_executable(gwin-input-lab WIN32 lab.cpp lab.rc)
    target_link_libraries(gwin-input-lab PRIVATE input_windows wtsapi32 advapi32 shell32)
endif()

if(BUILD_TESTING)
    add_executable(input_tests tests.cpp)
    target_link_libraries(input_tests PRIVATE input_policy)
    foreach(case C01 C02 C03 C05 C06)
        add_test(NAME input.${case} COMMAND input_tests ${case})
    endforeach()
    if(WIN32)
        target_link_libraries(input_tests PRIVATE input_windows)
        foreach(case C04 C06_native C06_provider)
            add_test(NAME input.${case} COMMAND input_tests ${case} CONFIGURATIONS Release)
            set_tests_properties(input.${case} PROPERTIES RUN_SERIAL TRUE TIMEOUT 30)
        endforeach()
    endif()
endif()

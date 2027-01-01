if(WIN32)
    set(GWIN_PILOT_DEVICE_DIGEST "" CACHE STRING "Local SHA-256 of the owner-authorized SMBIOS system UUID bytes")
    string(LENGTH "${GWIN_PILOT_DEVICE_DIGEST}" gwin_pilot_digest_length)
    if(GWIN_PILOT_DEVICE_DIGEST AND
       (NOT gwin_pilot_digest_length EQUAL 64 OR NOT GWIN_PILOT_DEVICE_DIGEST MATCHES "^[0-9A-Fa-f]+$"))
        message(FATAL_ERROR "GWIN_PILOT_DEVICE_DIGEST must contain 64 hex digits or be empty")
    endif()
    string(TOUPPER "${GWIN_PILOT_DEVICE_DIGEST}" gwin_pilot_digest)
    option(GWIN_D301_TOPOLOGY_PILOT "Build the audited read-only D301 pilot for the bound G16" OFF)
    if(GWIN_D301_TOPOLOGY_PILOT AND (NOT MSVC OR NOT gwin_pilot_digest))
        message(FATAL_ERROR "D301 requires the MSVC x64 build and local G16 device binding")
    endif()
    option(GWIN_CONTROLLED_LAUNCH "Build controlled launch for the bound G16" OFF)
    if(GWIN_CONTROLLED_LAUNCH)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS launch-profiles.txt)
        file(READ "${CMAKE_CURRENT_SOURCE_DIR}/launch-profiles.txt" gwin_launch_profiles_text)
        if(gwin_launch_profiles_text MATCHES "\\)GwinProfiles\"")
            message(FATAL_ERROR "Invalid launch policy delimiter")
        endif()
        configure_file(launch_profiles.hpp.in launch_profiles.hpp @ONLY)
        if(NOT MSVC OR NOT gwin_pilot_digest)
            message(FATAL_ERROR "Controlled launch requires the MSVC x64 build and local G16 device binding")
        endif()
        add_executable(gwin-launch-fixture WIN32 launch_fixture.cpp)
        target_include_directories(gwin-launch-fixture PRIVATE ${PROJECT_SOURCE_DIR})
        target_compile_definitions(gwin-launch-fixture PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
        target_compile_options(gwin-launch-fixture PRIVATE /W4 /permissive- /utf-8)
        target_link_options(gwin-launch-fixture PRIVATE "/MANIFESTUAC:level='asInvoker'")
        target_link_libraries(gwin-launch-fixture PRIVATE user32)
        set_target_properties(gwin-launch-fixture PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/controlled-launch"
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
        set(gwin_launch_pin "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/launch_fixture_pin.hpp")
        add_custom_command(OUTPUT "${gwin_launch_pin}"
            COMMAND ${CMAKE_COMMAND} "-Dfixture=$<TARGET_FILE:gwin-launch-fixture>" "-Doutput=${gwin_launch_pin}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/Pin-LaunchFixture.cmake"
            DEPENDS gwin-launch-fixture "${CMAKE_CURRENT_SOURCE_DIR}/Pin-LaunchFixture.cmake" VERBATIM)
        add_custom_target(gwin-launch-pin DEPENDS "${gwin_launch_pin}")
    endif()
    set(gwin_app_sources main.cpp interaction_diagnostics.cpp ../platform/windows/activation_pilot.cpp ../ui/session_inspector/inspector.cpp
        ../ui/session_inspector/projection.cpp ../ui/rendering/cards.cpp ../ui/top_bar.cpp
        ../ui/activities_overview/overview_host.cpp ../ui/activities_overview/overview_controller.cpp
        ../ui/activities_overview/application_grid.cpp ../ui/activities_overview/application_organization.cpp
        ../ui/activities_overview/application_library.cpp ../ui/activities_overview/favorites_dash.cpp
        ../ui/activities_overview/search_groups.cpp ../ui/activities_overview/organization_gestures.cpp
        ../platform/windows/controlled_launch.cpp ../platform/windows/shell_companion.cpp
        ../platform/windows/workspace_qualification.cpp ../platform/windows/workspace_com_acquisition.cpp)
    execute_process(COMMAND git rev-parse --short=12 HEAD WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        OUTPUT_VARIABLE gwin_revision OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(NOT gwin_revision)
        set(gwin_revision unknown)
    endif()
    function(gwin_app target)
        add_executable(${target} WIN32 ${gwin_app_sources})
        target_include_directories(${target} PRIVATE ${PROJECT_SOURCE_DIR})
        target_compile_definitions(${target} PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN
            GWIN_BUILD_REVISION=L"${gwin_revision}" GWIN_BUILD_CONFIG=L"$<CONFIG>"
            GWIN_COMPILER_VERSION=L"${CMAKE_CXX_COMPILER_VERSION}"
            GWIN_SDK_VERSION=L"${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}" GWIN_PILOT_DEVICE_DIGEST="${gwin_pilot_digest}")
        target_link_libraries(${target} PRIVATE shell32 comdlg32 comctl32 d2d1 dwrite dwmapi bcrypt oledb gwin-platform-windows
            gwin-overview gwin-app-source ole32 wtsapi32 version psapi)
        if(GWIN_D301_TOPOLOGY_PILOT)
            target_compile_definitions(${target} PRIVATE GWIN_D301_TOPOLOGY_PILOT)
        endif()
        if(GWIN_CONTROLLED_LAUNCH)
            target_link_libraries(${target} PRIVATE wintrust crypt32 xmllite shlwapi windowsapp uuid)
            add_dependencies(${target} gwin-launch-pin)
            target_compile_definitions(${target} PRIVATE GWIN_CONTROLLED_LAUNCH)
            target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>" "${CMAKE_CURRENT_BINARY_DIR}")
        endif()
        if(MSVC)
            target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
            target_sources(${target} PRIVATE gwinnome.manifest)
        endif()
    endfunction()
    gwin_app(gwinnome)
    if(BUILD_TESTING)
        gwin_app(gwinnome-activation-check)
        target_compile_definitions(gwinnome-activation-check PRIVATE GWIN_ACTIVATION_TEST)
    endif()
endif()

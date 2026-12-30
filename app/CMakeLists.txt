if(WIN32)
    set(GWIN_PILOT_DEVICE_DIGEST "" CACHE STRING "Local SHA-256 of the owner-authorized SMBIOS system UUID bytes")
    string(LENGTH "${GWIN_PILOT_DEVICE_DIGEST}" gwin_pilot_digest_length)
    if(GWIN_PILOT_DEVICE_DIGEST AND
       (NOT gwin_pilot_digest_length EQUAL 64 OR NOT GWIN_PILOT_DEVICE_DIGEST MATCHES "^[0-9A-Fa-f]+$"))
        message(FATAL_ERROR "GWIN_PILOT_DEVICE_DIGEST must contain 64 hex digits or be empty")
    endif()
    string(TOUPPER "${GWIN_PILOT_DEVICE_DIGEST}" gwin_pilot_digest)
    set(gwin_app_sources main.cpp interaction_diagnostics.cpp ../platform/windows/activation_pilot.cpp ../ui/session_inspector/inspector.cpp
        ../ui/session_inspector/projection.cpp ../ui/rendering/cards.cpp
        ../ui/activities_overview/overview_host.cpp ../ui/activities_overview/overview_controller.cpp
        ../ui/activities_overview/application_grid.cpp)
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
        target_link_libraries(${target} PRIVATE shell32 comdlg32 comctl32 d2d1 dwrite dwmapi bcrypt gwin-platform-windows
            gwin-overview gwin-app-source)
        if(MSVC)
            target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
            target_link_options(${target} PRIVATE "/MANIFESTINPUT:${CMAKE_CURRENT_SOURCE_DIR}/gwinnome.manifest")
        endif()
    endfunction()
    gwin_app(gwinnome)
    if(BUILD_TESTING)
        gwin_app(gwinnome-activation-check)
        target_compile_definitions(gwinnome-activation-check PRIVATE GWIN_ACTIVATION_TEST)
    endif()
endif()

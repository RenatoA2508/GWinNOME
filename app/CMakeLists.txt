if(WIN32)
    add_executable(gwinnome WIN32 main.cpp interaction_diagnostics.cpp ../ui/session_inspector/inspector.cpp
        ../ui/session_inspector/projection.cpp ../ui/rendering/cards.cpp
        ../ui/activities_overview/overview_host.cpp ../ui/activities_overview/overview_controller.cpp)
    target_include_directories(gwinnome PRIVATE ${PROJECT_SOURCE_DIR})
    target_compile_definitions(gwinnome PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
    execute_process(COMMAND git rev-parse --short=12 HEAD WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        OUTPUT_VARIABLE gwin_revision OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(NOT gwin_revision)
        set(gwin_revision unknown)
    endif()
    target_compile_definitions(gwinnome PRIVATE GWIN_BUILD_REVISION=L"${gwin_revision}"
        GWIN_BUILD_CONFIG=L"$<CONFIG>" GWIN_COMPILER_VERSION=L"${CMAKE_CXX_COMPILER_VERSION}"
        GWIN_SDK_VERSION=L"${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")
    target_link_libraries(gwinnome PRIVATE shell32 comdlg32 d2d1 dwrite gwin-platform-windows gwin-overview)
    if(MSVC)
        target_compile_options(gwinnome PRIVATE /W4 /permissive- /utf-8)
        target_link_options(gwinnome PRIVATE "/MANIFESTINPUT:${CMAKE_CURRENT_SOURCE_DIR}/gwinnome.manifest")
    endif()
endif()

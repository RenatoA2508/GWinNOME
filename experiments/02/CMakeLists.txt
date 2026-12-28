if(MSVC)
    add_compile_options(/W4 /permissive- /utf-8 /EHsc)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_executable(render_policy_tests tests.cpp)
    foreach(case geometry generations motion)
        add_test(NAME render.${case} COMMAND render_policy_tests ${case})
    endforeach()
endif()

if(WIN32)
    add_compile_definitions(UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
    add_executable(gwin-render-lab WIN32 lab.cpp graphics.cpp fixtures.cpp capture.cpp access.cpp)
    target_link_libraries(gwin-render-lab PRIVATE d2d1 dwrite dcomp d3d11 dxgi dwmapi
        runtimeobject windowsapp wtsapi32 shell32 ole32 user32 gdi32 psapi shcore windowscodecs
        comctl32 uiautomationcore oleaut32)
    add_executable(gwin-dwm-timing dwm_timing.cpp)
    target_link_libraries(gwin-dwm-timing PRIVATE dwmapi d3d11 user32)
endif()

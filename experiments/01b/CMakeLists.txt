if(BUILD_TESTING)
    add_executable(window_state_tests tests.cpp)
    set_target_properties(window_state_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")
    foreach(suite IN ITEMS identity lifecycle overflow recovery silent incremental delayed interleaved intake)
        add_test(NAME state.${suite} COMMAND window_state_tests ${suite})
    endforeach()
endif()

if(WIN32)
    if(BUILD_TESTING)
        set(ps64 "$ENV{SystemRoot}/System32/WindowsPowerShell/v1.0/powershell.exe")
        if(EXISTS "$ENV{SystemRoot}/Sysnative/WindowsPowerShell/v1.0/powershell.exe")
            set(ps64 "$ENV{SystemRoot}/Sysnative/WindowsPowerShell/v1.0/powershell.exe")
        endif()
        add_test(NAME state.windows COMMAND "${ps64}" -NoProfile -File
            "${PROJECT_SOURCE_DIR}/scripts/Test-GWinNOME01B.ps1"
            -Bin "$<TARGET_FILE_DIR:gwin-window-observer>"
            -OutputRoot "${CMAKE_BINARY_DIR}/state-tests")
        set_tests_properties(state.windows PROPERTIES RUN_SERIAL TRUE TIMEOUT 90)
    endif()
    add_executable(gwin-window-observer WIN32 observer.cpp snapshot.cpp)
    target_link_libraries(gwin-window-observer PRIVATE user32 advapi32 shell32 dwmapi wtsapi32)
    add_executable(gwin-window-fixture WIN32 fixture.cpp)
    target_link_libraries(gwin-window-fixture PRIVATE user32 advapi32 shell32)
    foreach(app IN ITEMS gwin-window-observer gwin-window-fixture)
        target_compile_definitions(${app} PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN
            NOMINMAX WINVER=0x0A00 _WIN32_WINNT=0x0A00)
        target_compile_options(${app} PRIVATE /W4 /permissive- /utf-8)
        set_target_properties(${app} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")
    endforeach()
endif()

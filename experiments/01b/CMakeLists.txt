if(BUILD_TESTING)
    add_executable(window_state_tests tests.cpp)
    set_target_properties(window_state_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")
    foreach(suite IN ITEMS identity lifecycle overflow recovery silent)
        add_test(NAME state.${suite} COMMAND window_state_tests ${suite})
    endforeach()
endif()

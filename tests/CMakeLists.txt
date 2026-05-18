enable_testing()

# Create basic test executable
add_executable(rtype_tests
    engine/test_engine.cpp
)

target_include_directories(rtype_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/engine/include
    ${CMAKE_SOURCE_DIR}/client/include
    ${CMAKE_SOURCE_DIR}/server/include
)

target_link_libraries(rtype_tests PRIVATE engine)

# Add the test
add_test(NAME rtype_unit_tests COMMAND rtype_tests)

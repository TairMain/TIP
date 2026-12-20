add_executable(test_sqlcsv
    test_csv.cpp
    test_query.cpp
    test_engine.cpp
)
target_link_libraries(test_sqlcsv PRIVATE sqlcsv_core)
target_compile_definitions(test_sqlcsv PRIVATE
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
)
add_test(NAME sqlcsv_tests COMMAND test_sqlcsv)
find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
add_test(NAME acceptance COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/run.py" "$<TARGET_FILE:sqlcsv>")
set_tests_properties(acceptance PROPERTIES TIMEOUT 90)

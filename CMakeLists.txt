cmake_minimum_required(VERSION 3.16)
project(sqlcsv VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    add_compile_options(/utf-8 /W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(sqlcsv_core STATIC
    src/utils.cpp
    src/csv.cpp
    src/query.cpp
    src/aggregate.cpp
    src/engine.cpp
    src/printer.cpp
)
target_include_directories(sqlcsv_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(sqlcsv src/main.cpp)
target_link_libraries(sqlcsv PRIVATE sqlcsv_core)

option(SQLCSV_BUILD_TESTS "Build tests" ON)
if(SQLCSV_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

install(TARGETS sqlcsv RUNTIME DESTINATION .)
install(DIRECTORY examples DESTINATION .)
install(FILES START.txt DESTINATION .)
set(CPACK_GENERATOR ZIP)
set(CPACK_PACKAGE_FILE_NAME "sqlcsv-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
include(CPack)

cmake_minimum_required(VERSION 3.20)

project(PPOISLab4 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LAB4_ENABLE_COVERAGE "Enable coverage instrumentation for tests" OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(Catch2 3 REQUIRED)

add_library(lab4_core INTERFACE)

target_include_directories(lab4_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

enable_testing()

add_executable(lab4_tests
    tests/graph/orthogonal_graph_tests.cpp
    tests/sorting/merge_sort_tests.cpp
    tests/sorting/bozo_sort_tests.cpp
)

target_link_libraries(lab4_tests PRIVATE
    lab4_core
    Catch2::Catch2WithMain
)

if(LAB4_ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(lab4_tests PRIVATE --coverage -O0 -g)
        target_link_options(lab4_tests PRIVATE --coverage)
    else()
        message(FATAL_ERROR "Coverage is configured only for Clang and GCC.")
    endif()
endif()

include(Catch)
catch_discover_tests(lab4_tests)

add_executable(lab4_sorting
    src/main.cpp
)

target_link_libraries(lab4_sorting PRIVATE lab4_core)

cmake_minimum_required(VERSION 3.16)
project(analyzer CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /utf-8 /wd4100 /wd4458)
else()
    add_compile_options(-Wall -Wextra)
endif()

include_directories(include)

file(GLOB_RECURSE SRC_FILES "src/*.cpp")
add_executable(analyzer ${SRC_FILES})

file(GLOB TEST_FILES "tests/test_*.cpp")
if(TEST_FILES)
    add_executable(run_tests ${TEST_FILES})
    target_include_directories(run_tests PRIVATE include)
endif()

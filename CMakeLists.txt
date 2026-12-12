cmake_minimum_required(VERSION 3.14)
project(DynamicArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
	googletest
	URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(ArrayTest tests/ArrayTest.cpp)
target_link_libraries(ArrayTest PRIVATE GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(ArrayTest)

cmake_minimum_required(VERSION 3.14)
project(lab5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(lab_lib STATIC
    src/memory_resource.cpp
    src/stack.cpp
)

add_executable(main main.cpp)
target_link_libraries(main lab_lib)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP FALSE
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Unit tests executable
add_executable(testss
    tests/test_memory_resource.cpp
    tests/test_stack.cpp
)
target_link_libraries(testss GTest::gtest_main lab_lib)
include(GoogleTest)
gtest_discover_tests(testss)
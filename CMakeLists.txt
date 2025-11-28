cmake_minimum_required(VERSION 3.16)
project(ForwardList LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror=return-type)
endif()

add_library(forward_list_lib INTERFACE)
target_include_directories(forward_list_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

include(FetchContent)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(test_forward_list test/test_forward_list.cpp)
add_executable(test_merge_sorted_lists test/test_merge_sorted_lists.cpp)

foreach(tgt IN ITEMS test_forward_list test_merge_sorted_lists)
  target_link_libraries(${tgt} PRIVATE forward_list_lib GTest::gtest_main)
  add_test(NAME ${tgt} COMMAND ${tgt})
endforeach()

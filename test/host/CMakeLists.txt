cmake_minimum_required(VERSION 3.24)
project(smart_room_tests LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
FetchContent_MakeAvailable(googletest)

set(LOGIC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../main/logic)

add_executable(logic_tests
    debouncer_test.cpp
    fan_controller_test.cpp
    light_controller_test.cpp
    ${LOGIC_DIR}/debouncer.cpp
    ${LOGIC_DIR}/fan_controller.cpp
    ${LOGIC_DIR}/light_controller.cpp
)
target_include_directories(logic_tests PRIVATE ${LOGIC_DIR})
target_compile_options(logic_tests PRIVATE -Wall -Wextra -Werror)
target_link_libraries(logic_tests PRIVATE GTest::gtest_main)

if(MINGW)
    target_link_options(logic_tests PRIVATE -static)
endif()

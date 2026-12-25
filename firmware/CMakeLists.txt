cmake_minimum_required(VERSION 3.13)
project(replug_controller C)

add_library(replug_sm STATIC src/replug_sm.c)
target_include_directories(replug_sm PUBLIC include)
target_compile_features(replug_sm PUBLIC c_std_11)
target_compile_options(replug_sm PRIVATE -Wall -Wextra -Wconversion -Wshadow)

# Tests run on the computer, not on the RP2354A.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR AND NOT CMAKE_CROSSCOMPILING)
    enable_testing()
    add_executable(test_replug_sm test/test_replug_sm.c)
    target_link_libraries(test_replug_sm PRIVATE replug_sm)
    target_compile_options(test_replug_sm PRIVATE -Wall -Wextra)
    add_test(NAME replug_sm COMMAND test_replug_sm)
endif()

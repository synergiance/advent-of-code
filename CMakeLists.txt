cmake_minimum_required(VERSION 3.10)
project(AdventOfCode)

set(CMAKE_CXX_STANDARD 20)

function(copy_dat_file target dat_file)
    add_custom_command(
            TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                "$<TARGET_PROPERTY:${target},SOURCE_DIR>/${dat_file}"
                "$<TARGET_PROPERTY:${target},BINARY_DIR>/${dat_file}"
    )
endfunction()

include_directories(include)

add_subdirectory(lib)
add_subdirectory(2022)
add_subdirectory(2026)
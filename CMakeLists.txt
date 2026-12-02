cmake_minimum_required(VERSION 3.16)
project("Advent of Code 2026" C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(aoc SHARED lib/file_parser.c lib/unique_linked_list.c)
target_include_directories(aoc PUBLIC include/)

add_executable(day1 src/day1.c)
target_link_libraries(day1 PRIVATE aoc)

cmake_minimum_required(VERSION 3.28)
project(aoc LANGUAGES CXX)

find_package(Eigen3 3.3 REQUIRED NO_MODULE)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(util INTERFACE)
target_include_directories(util INTERFACE src)

add_executable(day01 src/day01.cpp)
target_link_libraries(day01 PRIVATE util)

add_executable(day02 src/day02.cpp)
target_link_libraries(day02 PRIVATE util)

add_executable(day03 src/day03.cpp)
target_link_libraries(day03 PRIVATE util)

add_executable(day04 src/day04.cpp)
target_link_libraries(day04 PRIVATE util)

add_executable(day05 src/day05.cpp)
target_link_libraries(day05 PRIVATE util)

add_executable(day06 src/day06.cpp)
target_link_libraries(day06 PRIVATE util)

add_executable(day07 src/day07.cpp)
target_link_libraries(day07 PRIVATE util Eigen3::Eigen)

add_executable(day08 src/day08.cpp)
target_link_libraries(day08 PRIVATE util)

add_executable(day09 src/day09.cpp)
target_link_libraries(day09 PRIVATE util)
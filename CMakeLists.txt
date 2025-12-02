cmake_minimum_required(VERSION 4.0)
project(AOC2025)

set(CMAKE_CXX_STANDARD 23)
find_package(Boost REQUIRED)
add_executable(AOC2025 main.cpp
        main.cpp)
target_link_libraries(AOC2025 PRIVATE Boost::boost)

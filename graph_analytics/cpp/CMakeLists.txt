cmake_minimum_required(VERSION 3.14)
project(graph_analytics)

set(CMAKE_CXX_STANDARD 17)

find_package(Boost REQUIRED COMPONENTS graph)

add_executable(graph_analytics main.cpp)
target_link_libraries(graph_analytics Boost::graph)

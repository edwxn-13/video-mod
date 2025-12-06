cmake_minimum_required(VERSION 3.14)
project(myproject)

find_package(GLEW REQUIRED)
add_library(mylib INTERFACE)
target_link_libraries(mylib INTERFACE GLEW::GLEW)

cmake_minimum_required(VERSION 3.14)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(video-mod C CXX)
set(CMAKE_CXX_STANDARD 14)

add_subdirectory(lib/glfw)
add_subdirectory(lib/FFmpeg)

file(COPY shaders DESTINATION ${CMAKE_BINARY_DIR})
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})

add_library(glad STATIC lib/glad/src/glad.c)
target_include_directories(glad PUBLIC lib/glad/include/)

list(APPEND SOURCES
	src/main.cpp
	src/load_frame.cpp
	src/video_reader.cpp
	src/video_reader.hpp
	src/shader.cpp
	src/shader.h
	src/file.h
	src/file.cpp
	src/stb_image.h
  src/Plane/Plane.h
  src/Plane/Plane.cpp
)

add_executable(video-app ${SOURCES})

target_include_directories(video-app PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(
  video-app 
  FFmpeg  
  glad
  glfw 
)


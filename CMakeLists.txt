cmake_minimum_required(VERSION 3.20)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Releases>")

project(dygramap)
set(CMAKE_CXX_STANDARD 17)

#we define MY_SOURCES to be a list of all source files for this project
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(dygramap "$(MY_SOURCES)")

target_include_directories(hello PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include/")

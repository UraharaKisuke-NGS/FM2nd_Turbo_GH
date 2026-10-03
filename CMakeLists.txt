cmake_minimum_required(VERSION 4.3)
project(2DFM2nd_Turbo)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_executable(2DFM2nd_Turbo main.cpp)

target_link_libraries(2DFM2nd_Turbo PRIVATE SDL3::SDL3)
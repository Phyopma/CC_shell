cmake_minimum_required(VERSION 3.13)

project(shell-starter-cpp)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.hpp)

set(CMAKE_CXX_STANDARD 23) # Enable the C++23 standard


add_executable(shell ${SOURCE_FILES})

find_library(READLINE_LIBRARY readline)
if(NOT READLINE_LIBRARY)
    message(FATAL_ERROR "readline library not found")
endif()

target_link_libraries(shell PRIVATE readline)

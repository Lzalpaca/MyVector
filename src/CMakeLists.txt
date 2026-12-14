cmake_minimum_required(VERSION 3.20)
project(src LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(EXECUTABLE_OUTPUT_PATH ${EXECPATH})

include_directories(${HEADPATH})

file(GLOB SRC ${SRCPATH}/*.cpp)

add_library(stl STATIC ${SRC})
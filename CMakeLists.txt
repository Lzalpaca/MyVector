cmake_minimum_required(VERSION 3.20)
project(Myvector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ROOTPATH ${CMAKE_CURRENT_SOURCE_DIR})
set(HEADPATH ${ROOTPATH}/include)
set(SRCPATH ${ROOTPATH}/src)
set(EXECPATH ${ROOTPATH}/bin)

include_directories(${HEADPATH} ${SRCPATH})

add_subdirectory(src)
add_subdirectory(test)
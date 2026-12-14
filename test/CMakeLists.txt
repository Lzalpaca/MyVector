cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(EXECUTABLE_OUTPUT_PATH ${EXECPATH})

include_directories(${HEADPATH})

add_executable(test_myvector test_myvector.cpp)
target_link_libraries(test_myvector stl)

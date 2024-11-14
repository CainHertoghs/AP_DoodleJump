cmake_minimum_required(VERSION 3.22)
project(DoodleJump)

set(CMAKE_CXX_STANDARD 17)

add_executable(DoodleJump
        main.cpp)

install(TARGETS DoodleJump
        RUNTIME DESTINATION bin)
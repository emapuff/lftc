cmake_minimum_required(VERSION 3.28)
project(labone)

set(CMAKE_CXX_STANDARD 17)

add_executable(labone main.cpp
        Token.h
        Token.cpp
        FIP.h
        FIP.cpp
        TS.h
        TS.cpp
)

cmake_minimum_required(VERSION 3.31)
project(final_exam)

set(CMAKE_CXX_STANDARD 20)

add_executable(final_exam main.cpp
        Client.cpp
        Client.h
        NetUtils.h
        Tag.h)

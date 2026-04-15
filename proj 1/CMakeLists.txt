cmake_minimum_required(VERSION 4.2)
project(proj_1 C)

set(CMAKE_C_STANDARD 11)

add_executable(proj_1
        index.c
        array.c
        array.h
        dictionary.c
        dictionary.h
        strings.c
        strings.h
)

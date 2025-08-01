cmake_minimum_required(VERSION 3.31)
project(Parking_Garage_System C)

set(CMAKE_C_STANDARD 11)

add_executable(Parking_Garage_System main.c
        garage.c
        io.h
        io.c
        functions.c
        functions.h
        tests/test_garage.c
        tests/test_functions.c
        garage.h)

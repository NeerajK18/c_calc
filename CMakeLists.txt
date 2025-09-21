cmake_minimum_required(VERSION 4.0)
project(c_calc C)

set(CMAKE_C_STANDARD 11)

add_executable(c_calc
        calc.c
        basic_calc.c
        test.c
        stack_based_postfix_evaluator.c
        full_calc.c
        full_calc.c)

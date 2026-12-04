cmake_minimum_required(VERSION 3.20)
project(Lab3Translator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    translator.cpp
    main.cpp
    test_translator.cpp
    test_vector.cpp
    test_stack.cpp
    test_queue.cpp
)

add_executable(Lab3Translator ${SOURCES})
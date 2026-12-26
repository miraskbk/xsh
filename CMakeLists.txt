cmake_minimum_required(VERSION 3.23)
project(xsh)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(xsh
        src/main.cpp
        src/tokenizer.cpp
        src/tokenizer.hpp
        src/parser.hpp
        src/parser.cpp
)
target_sources(xsh
        PRIVATE
        src/main.cpp
)



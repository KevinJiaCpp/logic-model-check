cmake_minimum_required(VERSION 3.25)
project(logic-model-check VERSION 1.0 LANGUAGES CXX)

# Force the use of C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add the executable and its source files
# Note: Header files (a.hpp, b.hpp) are included here so they 
# show up correctly in IDE project trees.
add_executable(logic
    src/main.cpp
    src/logic.hpp
    src/logic.cpp
    src/parse.hpp
    src/parse.cpp
	src/model_check.hpp
	src/model_check.cpp
)

# Enable common compiler warnings to keep your code clean
target_compile_options(logic PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
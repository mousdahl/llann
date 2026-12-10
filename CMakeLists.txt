cmake_minimum_required(VERSION 3.20)
project(llann LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add the include directory
include_directories(include)

# Create the executable
add_executable(llann src/main.cpp)

# Create the test executable
add_executable(llann_test 
    test/main.cpp
    test/primitives/test_vector.cpp
    test/primitives/test_matrix.cpp
    test/primitives/test_math.cpp
)

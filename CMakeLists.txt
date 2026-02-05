cmake_minimum_required(VERSION 3.20)
project(llann)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set Visual Studio 2022 as the generator
set(CMAKE_GENERATOR "Visual Studio 17 2022")

# Create the executable
add_executable(llann src/main.cpp)

# Optional: Set the startup project
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT llann)

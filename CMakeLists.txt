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
    test/test.cpp
    test/primitives/test_vector.cpp
    test/primitives/test_matrix.cpp
    test/primitives/test_math.cpp
)

# Look for the clang-format tool on the system path
find_program(CLANG_FORMAT_EXE NAMES clang-format clang-tool-chain-format)

if(CLANG_FORMAT_EXE)
    # Pull the source files from your existing executable or library target
    get_target_property(MY_FILES llann_test SOURCES)

    file(GLOB_RECURSE MY_HDRS 
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    )

    # Create the custom format automation target
    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXE} -i -style=file ${MY_FILES} ${MY_HDRS}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Running formatting template rules..."
    )
endif()


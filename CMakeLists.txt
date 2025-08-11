cmake_minimum_required(VERSION 3.12)
project(ngspice_simple_single VERSION 1.0.0 LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set C standard (for compatibility)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find NGSpice library
find_library(NGSPICE_LIBRARY
    NAMES ngspice
    PATHS
        /usr/lib
        /usr/local/lib
        /usr/lib/x86_64-linux-gnu
        /usr/lib64
        /opt/local/lib
    DOC "NGSpice library"
)

# Find NGSpice headers
find_path(NGSPICE_INCLUDE_DIR
    NAMES ngspice/sharedspice.h
    PATHS
        /usr/include
        /usr/local/include
        /opt/local/include
    DOC "NGSpice include directory"
)

# Check if NGSpice was found
if(NGSPICE_LIBRARY AND NGSPICE_INCLUDE_DIR)
    message(STATUS "Found NGSpice: ${NGSPICE_LIBRARY}")
    message(STATUS "NGSpice include: ${NGSPICE_INCLUDE_DIR}")
else()
    message(FATAL_ERROR "NGSpice not found!")
endif()

# Include directories
include_directories(${NGSPICE_INCLUDE_DIR})

# Create executables
# Original C version
add_executable(ngspice_simple_single_c main.c)
target_link_libraries(ngspice_simple_single_c ${NGSPICE_LIBRARY})

# New C++ version with Ngspice wrapper
add_executable(ngspice_simple_single main.cpp Ngspice.cpp)
target_link_libraries(ngspice_simple_single ${NGSPICE_LIBRARY})

# Serial version (backup)
add_executable(ngspice_serial main_serial.cpp Ngspice.cpp)
target_link_libraries(ngspice_serial ${NGSPICE_LIBRARY})

# Single test executable for parallel runner
add_executable(ngspice_single_test single_test.cpp Ngspice.cpp)
target_link_libraries(ngspice_single_test ${NGSPICE_LIBRARY})

# Parallel version
add_executable(ngspice_parallel main_parallel.cpp)
target_link_libraries(ngspice_parallel pthread)



# Show configuration
message(STATUS "")
message(STATUS "=== Simple Single Thread NGSpice ===")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "NGSpice found: ${NGSPICE_LIBRARY}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Executables:")
message(STATUS "  - ngspice_simple_single_c (C version)")
message(STATUS "  - ngspice_simple_single (C++ version)")
message(STATUS "  - ngspice_serial (Serial backup)")
message(STATUS "  - ngspice_single_test (Single test)")
message(STATUS "  - ngspice_parallel (Parallel version)")
message(STATUS "====================================")
message(STATUS "")

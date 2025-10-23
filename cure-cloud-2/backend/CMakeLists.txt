# CureCloud Backend CMakeLists.txt
# This file configures the build system for the C++ backend using Crow, AWS SDK, and libpqxx

# Set minimum CMake version
cmake_minimum_required(VERSION 3.10)

# Define project name and version
project(CureCloudBackend VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)

# Find PostgreSQL libraries
find_package(PostgreSQL REQUIRED)

# Find AWS SDK for C++
find_package(aws-cpp-sdk-core REQUIRED)
find_package(aws-cpp-sdk-s3 REQUIRED)

# Find libpqxx for PostgreSQL C++ interface
find_package(pqxx REQUIRED)

# Find Crow framework (assuming it's installed via vcpkg or similar)
find_package(Crow REQUIRED)

# Include directories
include_directories(${PostgreSQL_INCLUDE_DIRS})
include_directories(${CMAKE_SOURCE_DIR})

# Add executable
add_executable(CureCloudBackend main.cpp)

# Link libraries
target_link_libraries(CureCloudBackend 
    # PostgreSQL libraries
    ${PostgreSQL_LIBRARIES}
    pqxx::pqxx
    
    # AWS SDK libraries
    aws-cpp-sdk-core
    aws-cpp-sdk-s3
    
    # Crow framework
    Crow::Crow
    
    # System libraries for networking and SSL
    pthread
    ssl
    crypto
)

# Compiler-specific options
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(CureCloudBackend PRIVATE -Wall -Wextra)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(CureCloudBackend PRIVATE -Wall -Wextra)
endif()

# Installation rules
install(TARGETS CureCloudBackend
    RUNTIME DESTINATION bin
)

# Print configuration summary
message(STATUS "CureCloud Backend Configuration:")
message(STATUS "  PostgreSQL version: ${PostgreSQL_VERSION}")
message(STATUS "  PostgreSQL libraries: ${PostgreSQL_LIBRARIES}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")

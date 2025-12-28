cmake_minimum_required(VERSION 3.15)

project(FluxArena VERSION 1.0.0 LANGUAGES CXX)

# 1. Enforce C++17 standard (Required for std::byte and modern features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 2. Add library target
add_library(flux_core 
    src/arena.cpp
)

# 3. Setup Include Directories
# This allows usage of #include <flux/arena.hpp>
target_include_directories(flux_core PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 4. Compiler Warnings (Crucial for Systems Dev)
if(MSVC)
    target_compile_options(flux_core PRIVATE /W4 /WX)
else()
    target_compile_options(flux_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# 5. Build the test executable
add_executable(flux_test tests/main.cpp)
target_link_libraries(flux_test PRIVATE flux_core)

message(STATUS "FluxArena Configured. Ready to build.")
cmake_minimum_required(VERSION 3.10)
project(BSTPhonebook)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/Contact.cpp
    src/BSTPhonebook.cpp
    src/PerformanceTester.cpp
)

# Create library
add_library(phonebook STATIC ${SOURCES})

# Create main executable (for interactive use)
add_executable(phonebook_app src/main.cpp)
target_link_libraries(phonebook_app phonebook)

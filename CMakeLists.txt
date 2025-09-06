cmake_minimum_required(VERSION 3.10)
project(DeliveryManagementSystem)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find MySQL
find_package(MySQL REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${MYSQL_INCLUDE_DIR})

# Source files
file(GLOB SOURCES 
    "src/*.cpp"
    "src/models/*.cpp"
    "src/database/*.cpp"
    "src/utils/*.cpp"
)

# Create executable
add_executable(delivery_system ${SOURCES})

# Link libraries
target_link_libraries(delivery_system ${MYSQL_LIBRARY})

# Installation
install(TARGETS delivery_system DESTINATION bin)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/include/ DESTINATION include)

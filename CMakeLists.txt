cmake_minimum_required(VERSION 3.10)
project(SLAM_Project C)

# Global compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -O2 -g)

# Add subdirectories
add_subdirectory(slam_core)
add_subdirectory(apps/slam_cli)

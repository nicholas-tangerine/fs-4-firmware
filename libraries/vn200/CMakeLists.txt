cmake_minimum_required(VERSION 3.19)
project(vn200-imu VERSION 1.0.0)

add_library(vn200 STATIC
    VN200.cpp
    layouts.cpp
)
target_include_directories(vn200 PUBLIC .)
target_link_libraries(vn200 mbed-core-flags)

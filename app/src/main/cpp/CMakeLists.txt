cmake_minimum_required(VERSION 3.18)
project(panel)
add_library(panel SHARED main.cpp)
target_link_libraries(panel log android)

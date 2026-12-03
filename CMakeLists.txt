cmake_minimum_required(VERSION 3.14)
project(yzvstcomponents LANGUAGES CXX)

add_library(yzvstcomponents INTERFACE)
add_library(yzvstcomponents::yzvstcomponents ALIAS yzvstcomponents)

target_include_directories(yzvstcomponents INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
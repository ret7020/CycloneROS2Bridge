cmake_minimum_required(VERSION 3.20)
project(ROS2Integration C CXX)

# Toolchain
if(NOT CMAKE_TOOLCHAIN_FILE)
    message(FATAL_ERROR "Please specify a toolchain file!")
endif()

# messages
file(GLOB MSG_SOURCES "msgs/*.c")
add_executable(send_message main.cpp ${MSG_SOURCES})

# CycloneDDS dep
include(ExternalProject)
ExternalProject_Add(
    cyclonedds
    GIT_REPOSITORY https://github.com/eclipse-cyclonedds/cyclonedds.git
    CMAKE_ARGS
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
        -DCMAKE_INSTALL_PREFIX=${CMAKE_BINARY_DIR}/cyclonedds-install
        -DENABLE_SSL=NO
)
add_dependencies(send_message cyclonedds)

include_directories(${CMAKE_BINARY_DIR}/cyclonedds-install/include)
target_link_libraries(send_message ${CMAKE_BINARY_DIR}/cyclonedds-install/lib/libddsc.so)

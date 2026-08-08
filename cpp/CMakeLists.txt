cmake_minimum_required(VERSION 3.10)

project(GloveDetector)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

include_directories(
    ${OpenCV_INCLUDE_DIRS}
)

add_executable(
    glove_detector
    main.cpp
    detector.cpp
    utils.cpp
)

target_link_libraries(
    glove_detector
    ${OpenCV_LIBS}
)
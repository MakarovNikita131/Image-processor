cmake_minimum_required(VERSION 3.10)

project(image_processor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(image_processor
    source/main.cpp
    source/app.cpp
    source/argument_parser.cpp
    source/filter_factory.cpp
    source/image.cpp
    source/bmp.cpp
    source/filters/crop.cpp
    source/filters/grayscale.cpp
    source/filters/negative.cpp
    source/filters/matrix_filter.cpp
    source/filters/sharpening.cpp
    source/filters/edge.cpp
    source/filters/blur.cpp
    source/filters/circular_wrap.cpp
)

target_include_directories(image_processor PRIVATE source)
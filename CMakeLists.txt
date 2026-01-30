cmake_minimum_required(VERSION 3.16)

project(mx25328_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core SerialPort)

add_executable(mx25328_example
    src/main.cpp
    src/mx25328_protocol.h
    src/mx25328_frame.h
    src/mx25328_frame.cpp
    src/mx25328_connection.h
    src/mx25328_connection.cpp
)

target_link_libraries(mx25328_example
    PRIVATE Qt6::Core Qt6::SerialPort
)

target_compile_definitions(mx25328_example PRIVATE)

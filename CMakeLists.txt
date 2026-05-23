cmake_minimum_required(VERSION 3.14...4.3)
project(SensorParser CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

# --- nlohmann_json ---
set(JSON_INCLUDE_DIR "${CMAKE_BINARY_DIR}/third_party/include")
set(JSON_H_PATH "${JSON_INCLUDE_DIR}/nlohmann/json.hpp")

if(NOT EXISTS "${JSON_H_PATH}")
    file(MAKE_DIRECTORY "${JSON_INCLUDE_DIR}/nlohmann")
    file(DOWNLOAD "https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp" "${JSON_H_PATH}")
endif()

find_package(Threads REQUIRED)

add_executable(SensorParser
    src/main.cpp
    src/Config.cpp
    src/Parser.cpp
    src/Aggregator.cpp
)
target_include_directories(SensorParser PRIVATE "${JSON_INCLUDE_DIR}")
target_link_libraries(SensorParser PRIVATE Threads::Threads)

enable_testing()

add_executable(SensorTests
    tests/test_main.cpp
    src/Config.cpp
    src/Parser.cpp
    src/Aggregator.cpp
)
target_include_directories(SensorTests PRIVATE "${JSON_INCLUDE_DIR}" src)
target_link_libraries(SensorTests PRIVATE Threads::Threads)

add_test(NAME SensorTests COMMAND SensorTests)
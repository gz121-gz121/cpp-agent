cmake_minimum_required(VERSION 3.13)

project(gz-code VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 23)

file(GLOB SOURCE_FILES src/*.cpp src/*.hpp)

find_package(cpr CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(gz-code ${SOURCE_FILES})

target_link_libraries(gz-code PRIVATE cpr::cpr nlohmann_json::nlohmann_json)

if (MSVC)
    set(CMAKE_C_FLAGS /source-charset:utf-8)
endif()
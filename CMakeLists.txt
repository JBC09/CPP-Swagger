cmake_minimum_required(VERSION 3.31)

project(cloneSwagger)

set(CMAKE_CXX_STANDARD 20)

find_package(nlohmann_json CONFIG REQUIRED)

add_executable(cloneSwagger
        main.cpp
        CloneSwagger.cpp
        CloneSwagger.h
)

target_link_libraries(cloneSwagger PRIVATE nlohmann_json::nlohmann_json)

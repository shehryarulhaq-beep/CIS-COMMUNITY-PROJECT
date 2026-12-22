# CMakeLists.txt: the project file Qt Creator opens.
# Two programs:
#   cis_community  the application
#   tests          automatic checks (core + window); see README.md
cmake_minimum_required(VERSION 3.16)
project(cis_community LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)            # Qt 6 needs C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(cis_community src/main.cpp src/core.cpp src/core.h)
target_link_libraries(cis_community PRIVATE Qt6::Widgets)
# Remember where the project's data folder is, so the program finds it from ANY build folder.
target_compile_definitions(cis_community PRIVATE DEFAULT_DATA_DIR="${CMAKE_SOURCE_DIR}/data")

add_executable(tests src/tests.cpp src/core.cpp src/core.h)
target_link_libraries(tests PRIVATE Qt6::Widgets)
target_compile_definitions(tests PRIVATE SOURCE_DATA_DIR="${CMAKE_SOURCE_DIR}/data")

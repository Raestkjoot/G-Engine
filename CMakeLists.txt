cmake_minimum_required(VERSION 3.31)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(Engine)

add_subdirectory(Dependencies)

file(GLOB_RECURSE Source "Source/*.cpp" "Source/*.h")
add_executable(Engine "Source/Main.cpp" ${Source})

target_link_libraries(${PROJECT_NAME} PUBLIC Dependencies)

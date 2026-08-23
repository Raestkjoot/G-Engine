cmake_minimum_required(VERSION 3.1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(Hello)

# TODO: We probably want to use a flag instead so we can build both game/engine in either debug/release mode
#       Default should be debug-engine
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(ENGINE_BUILD)
else()
    add_compile_definitions(GAME_BUILD)
endif()

file(GLOB_RECURSE Source "Source/*.cpp" "Source/*.h")
add_subdirectory(Dependencies)

add_executable(Hello "Source/Main.cpp" ${Source})
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source)
target_link_libraries(${PROJECT_NAME} PUBLIC Dependencies)

target_compile_options(Hello PRIVATE
    $<$<CONFIG:Debug>:-g -Wall -Wextra -pedantic>
    $<$<CONFIG:Release>:-O3>
)

target_compile_definitions(Hello PRIVATE
    $<$<CONFIG:Debug>:BUILD_DEBUG>
    $<$<CONFIG:Release>:BUILD_RELEASE>
)

# Copy assets to output path
file(COPY Assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Debug)
file(COPY Assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Release)
file(COPY Assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

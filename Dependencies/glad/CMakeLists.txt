include_directories(include)
add_library(glad STATIC "include/glad/gl.h;src/gl.c")
target_include_directories(glad INTERFACE
   "${CMAKE_CURRENT_LIST_DIR}/include")

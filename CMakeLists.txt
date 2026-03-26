cmake_minimum_required(VERSION 3.16)
project(hello)

# set the output directory for built objects
# this makes sure that the dynamic library goes into the build directory automatically
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)

# create your game executable target as usual
add_executable(hello hello.c)

# link to the actual SDL3, SDL3_image libraries
target_link_libraries(hello PRIVATE SDL3_image::SDL3_image SDL3::SDL3)

cmake_minimum_required(VERSION 3.16)
project(WorldRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(WorldRenderer
    src/main.cpp
)

target_include_directories(WorldRenderer PRIVATE include)
target_link_libraries(WorldRenderer PRIVATE OpenGL::GL glfw)

# Optional: install
install(TARGETS WorldRenderer RUNTIME DESTINATION bin)

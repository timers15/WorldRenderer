cmake_minimum_required(VERSION 3.16)
project(WorldRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

# Find packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(WorldRenderer
    main.cpp
	Timer.cpp
)

target_link_libraries(WorldRenderer PRIVATE OpenGL::GL glfw)

# Optional: install
install(TARGETS WorldRenderer RUNTIME DESTINATION bin)

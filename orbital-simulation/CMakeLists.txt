# AI use: The build proccess is almost entierly generated with AI.
#         with me primarily using unix based OS's it was challenge
#         to get it setup by myself. I've expanded this CMake file
#         as I've added more files to this project, updating all the links.


cmake_minimum_required(VERSION 3.14)
project(OrbitalSimulation)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(OpenGL_GL_PREFERENCE GLVND)

find_package(OpenGL REQUIRED)

# Automatically fetch and build GLFW and GLM for Windows/MinGW
include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL ""FORCE)


FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)
FetchContent_MakeAvailable(glfw glm)

add_executable(orbital_engine 
    src/main.cpp 
    src/glad.c
    src/Sphere.cpp
    src/Planet.cpp
    src/SolarSytem.cpp
    src/Texture.cpp
    src/Circle.cpp
    src/Skybox.cpp
    src/Mesh.cpp
    src/Model.cpp
    src/AsteroidBelt.cpp
    src/OrbitLine.cpp
)

if(MINGW)
    target_link_options(orbital_engine PRIVATE -static -static-libgcc -static-libstdc++)
endif()

target_link_libraries(orbital_engine 
    glfw
    glm::glm
    OpenGL::GL 
    ${CMAKE_DL_LIBS}
)

target_include_directories(orbital_engine PRIVATE ${CMAKE_SOURCE_DIR}/include)

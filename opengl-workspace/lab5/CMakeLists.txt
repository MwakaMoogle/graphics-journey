# Exercise 1: Start
add_executable(lab5_start lab5start.cpp cube_tex.cpp quad_tex.cpp sphere_tex.cpp)
target_link_libraries(lab5_start core_engine)

target_include_directories(lab5_start PRIVATE ${CMAKE_SOURCE_DIR}/src)


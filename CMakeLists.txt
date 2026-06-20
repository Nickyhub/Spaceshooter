cmake_minimum_required(VERSION 3.16)

project(Spaceshooter)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/)
set(RAYLIB_PATH ${CMAKE_SOURCE_DIR}/src/vendor/raylib)
set(GLM_PATH ${CMAKE_SOURCE_DIR}/src/vendor/GLM/glm)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB SRC_FILES
    src/*.cpp
)

add_executable(Spaceshooter ${SRC_FILES}
    src/TextureAtlas.cpp
    src/TextureAtlas.h
    src/Enemy.h
    src/Player.h
    src/Game.h
    src/Game.cpp
    src/Animation.h
    src/Animation.cpp
    src/UI.cpp
    src/Particle.h)


target_include_directories(Spaceshooter PRIVATE
    ${RAYLIB_PATH}/include
)

target_include_directories(Spaceshooter PRIVATE
    ${GLM_PATH}
)

target_link_directories(Spaceshooter PRIVATE
    ${RAYLIB_PATH}/lib
)

target_link_libraries(Spaceshooter PRIVATE
    raylib
    opengl32
    gdi32
    winmm
)
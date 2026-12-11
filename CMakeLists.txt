cmake_minimum_required(VERSION 3.25..3.41)
project(genesis 
    VERSION 1.0.0
    DESCRIPTION "A new beginning"
    LANGUAGES CXX C
)

find_package(OpenGL REQUIRED)
add_subdirectory(thirdparty/glfw-3.5.1)
add_subdirectory(thirdparty/glm-1.0.3/include/glm)

set(genesis.dependencies.source
    thirdparty/glad/src/gl.c
)

add_library(genesis.dependencies STATIC ${genesis.dependencies.source})
target_include_directories(genesis.dependencies PRIVATE thirdparty/glad/include )
target_link_libraries(genesis.dependencies glfw glm OpenGL::GL)

set(genesis.engine.source
    engine/include/engine/types/Common.h
    engine/include/engine/util/Debugger.h
    engine/include/engine/util/Logger.h
    engine/include/engine/Engine.h
    engine/include/engine/Game.h
    engine/include/engine/Window.h

    engine/src/Engine.cpp
    engine/src/Window.cpp
)

add_library(genesis.engine STATIC ${genesis.engine.source})
target_compile_features(genesis.engine PRIVATE cxx_std_17)
target_include_directories(genesis.engine 
    PRIVATE thirdparty/glad/include 
    PRIVATE thirdparty/glfw-3.5.1/include 
    PRIVATE thirdparty/glm-1.0.3/include
    PRIVATE engine/include
)
target_link_libraries(genesis.engine genesis.dependencies)

add_custom_target(genesis_copy_shaders
    COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_FILE_DIR:genesis.engine>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/engine/shaders $<TARGET_FILE_DIR:genesis.engine>/shaders
)

add_executable(pong 
    games/pong/Pong.h
    games/pong/Pong.cpp
    games/pong/Main.cpp
)
target_compile_features(pong PRIVATE cxx_std_17)
target_include_directories(pong PRIVATE engine/include)
target_link_libraries(pong genesis.engine)

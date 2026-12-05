cmake_minimum_required(VERSION 3.16)

project(Aquarium LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

# Où sont GLFW, GLEW et GLM ?
#  1) dans third_party/ du projet s'il existe (Windows, Linux, tout),
#  2) sinon sous Windows : C:/Users/timer/third_party,
#  3) sinon (Linux) : les paquets du système (libglfw3-dev, libglew-dev, libglm-dev).
set(UTILISER_THIRD_PARTY OFF)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/glfw")
    set(THIRD_PARTY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party")
    set(UTILISER_THIRD_PARTY ON)
elseif(WIN32 AND EXISTS "C:/Users/timer/third_party/glfw")
    set(THIRD_PARTY_DIR "C:/Users/timer/third_party")
    set(UTILISER_THIRD_PARTY ON)
endif()

if(UTILISER_THIRD_PARTY)
    set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_WAYLAND  OFF CACHE BOOL "" FORCE)
    add_subdirectory(${THIRD_PARTY_DIR}/glfw ${CMAKE_BINARY_DIR}/glfw_build)

    add_library(glew_static STATIC ${THIRD_PARTY_DIR}/glew/glew.c)
    target_include_directories(glew_static PUBLIC ${THIRD_PARTY_DIR}/glew/include)
    target_compile_definitions(glew_static PUBLIC GLEW_STATIC)
    target_link_libraries(glew_static PUBLIC OpenGL::GL)
else()
    find_package(glfw3 REQUIRED)
    find_package(GLEW REQUIRED)
endif()

add_executable(Aquarium
    main.cpp
    renderer.h renderer.cpp
    vertexarray.h vertexarray.cpp
    vertexbuffer.h vertexbuffer.cpp
    uvbuffer.h uvbuffer.cpp
    shader.h shader.cpp
    texture.h texture.cpp
    object.h object.cpp
    camera.h camera.cpp
    controls.h controls.cpp
    fpscontrols.h fpscontrols.cpp
    navigationcontrols.h navigationcontrols.cpp
    suivipoissoncontrols.h suivipoissoncontrols.cpp
    stb_image/stb_image.h stb_image/stb_image.cpp
    poisson.h poisson.cpp
    poisson_mesh.h
    decor_realiste.h
    predateur.h predateur.cpp
    aquarium.h aquarium.cpp
    shaders/SimpleVertexShader.vertexshader
    shaders/SimpleFragmentShader.fragmentshader
)

target_sources(Aquarium PRIVATE README.md)
target_compile_definitions(Aquarium PRIVATE
    PROJECT_DIR="${CMAKE_SOURCE_DIR}"
    GLM_ENABLE_EXPERIMENTAL)

if(UTILISER_THIRD_PARTY)
    target_include_directories(Aquarium PRIVATE ${THIRD_PARTY_DIR}/glm)
    target_link_libraries(Aquarium PRIVATE glfw glew_static OpenGL::GL)
else()
    target_link_libraries(Aquarium PRIVATE glfw GLEW::GLEW OpenGL::GL)
endif()

if(MINGW)
    target_link_options(Aquarium PRIVATE -static)
endif()

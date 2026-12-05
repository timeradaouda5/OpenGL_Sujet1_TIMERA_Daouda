#ifndef POISSON_MESH_H
#define POISSON_MESH_H



#include <vector>
#include <glm/glm.hpp>

inline const std::vector<glm::vec3> poisson_vertex_buffer = {
        glm::vec3(-0.5f, 1.0f,-0.5f),
        glm::vec3(-0.5f, 1.0f, 0.5f),
        glm::vec3(-0.5f,-1.0f,-0.5f),

        glm::vec3(-0.5f,-1.0f,-0.5f),
        glm::vec3(-0.5f, 1.0f, 0.5f),
        glm::vec3(-0.5f,-1.0f, 0.5f),

        glm::vec3(-0.5f, 1.0f,-0.5f),
        glm::vec3(-0.5f,-1.0f,-0.5f),
        glm::vec3( 0.0f, 0.0f, 0.0f),

        glm::vec3(-0.5f, 1.0f, 0.5f),
        glm::vec3(-0.5f, 1.0f,-0.5f),
        glm::vec3( 0.0f, 0.0f, 0.0f),

        glm::vec3(-0.5f,-1.0f, 0.5f),
        glm::vec3(-0.5f, 1.0f, 0.5f),
        glm::vec3( 0.0f, 0.0f, 0.0f),

        glm::vec3(-0.5f,-1.0f,-0.5f),
        glm::vec3(-0.5f,-1.0f, 0.5f),
        glm::vec3( 0.0f, 0.0f, 0.0f),

        glm::vec3( 0.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f, 0.5f,-0.5f),
        glm::vec3( 1.0f, 0.5f, 0.5f),

        glm::vec3( 0.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f, 0.5f, 0.5f),
        glm::vec3( 1.0f,-0.5f, 0.5f),

        glm::vec3( 0.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f,-0.5f, 0.5f),
        glm::vec3( 1.0f,-0.5f,-0.5f),

        glm::vec3( 0.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f,-0.5f,-0.5f),
        glm::vec3( 1.0f, 0.5f,-0.5f),

        glm::vec3( 1.0f, 0.5f, 0.5f),
        glm::vec3( 1.0f, 0.5f,-0.5f),
        glm::vec3( 2.0f, 0.0f, 0.0f),

        glm::vec3( 1.0f, 0.5f, 0.5f),
        glm::vec3( 2.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f,-0.5f, 0.5f),

        glm::vec3( 1.0f,-0.5f, 0.5f),
        glm::vec3( 2.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f,-0.5f,-0.5f),

        glm::vec3( 1.0f,-0.5f,-0.5f),
        glm::vec3( 2.0f, 0.0f, 0.0f),
        glm::vec3( 1.0f, 0.5f,-0.5f)
    };

    inline const std::vector<glm::vec2> poisson_uv_buffer = {
        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.25f, 0.0f),
        glm::vec2(0.0f,  0.25f),

        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.25f, 0.0f),
        glm::vec2(0.25f, 0.25f),

        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.25f, 0.125f),

        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.25f, 0.125f),

        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.25f, 0.125f),

        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.25f, 0.125f),

        glm::vec2(0.0f,  0.125f),
        glm::vec2(0.25f, 0.0f),
        glm::vec2(0.25f, 0.25f),

        glm::vec2(0.73f, 0.125f),
        glm::vec2(1.0f,  0.0f),
        glm::vec2(1.0f,  0.25f),

        glm::vec2(0.0f,  0.125f),
        glm::vec2(0.25f, 0.25f),
        glm::vec2(0.25f, 0.0f),

        glm::vec2(0.73f, 0.125f),
        glm::vec2(1.0f,  0.25f),
        glm::vec2(1.0f,  0.0f),

        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.25f, 0.125f),

        glm::vec2(0.0f,  0.73f),
        glm::vec2(0.25f, 0.875f),
        glm::vec2(0.0f,  1.0f),

        glm::vec2(0.0f,  0.25f),
        glm::vec2(0.0f,  0.0f),
        glm::vec2(0.25f, 0.125f),

        glm::vec2(0.0f,  1.0f),
        glm::vec2(0.25f, 0.875f),
        glm::vec2(0.0f,  0.73f),
    };


#endif // POISSON_MESH_H

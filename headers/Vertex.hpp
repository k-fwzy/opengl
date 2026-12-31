#pragma once

#include <glad/glad.h>
#include "core_types.hpp"

using namespace core;

struct
VertexAttribute { GLuint location;
                    GLint components;
                    GLenum type;
                    GLboolean normalized;
                    GLsizei offset; };
struct
VertexLayout { Vec<VertexAttribute>
                    attributes;
                isize stride; };

inline VertexLayout
default_layout(
    void
){
    return VertexLayout {
        .attributes = {
            { 0, 3, GL_FLOAT, GL_FALSE, 0 },
            { 1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(f32) }
        },
        .stride = 6 * sizeof(f32),
    };
}

struct
Vertex { glm::vec3 pos,
                    color; };

inline void
configure_vert_attrib(
    const VertexLayout& layout
){
    for(const auto& a: layout.attributes){
        glEnableVertexAttribArray(a.location);
        glVertexAttribPointer(a.location,
                                a.components,
                                a.type,
                                a.normalized,
                                layout.stride,
                            reinterpret_cast<const void*>(a.offset));
    }
}

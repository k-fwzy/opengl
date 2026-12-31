#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <span>
#include <utility>
#include <cstdint>

#include "core_types.hpp"
#include "Error.hpp"
using iz = core::isize;

#include "Vertex.hpp"

using namespace core;

class
StaticMesh {
private:
    GLuint vao_{0},
            vbo_{0},
            ebo_{0};
    GLsizei idx_count_{0};

    void
    destroy(
        void
    ) noexcept {
        if(ebo_)
            glDeleteBuffers(1, &ebo_);
        if(vbo_)
            glDeleteBuffers(1, &vbo_);
        if(vao_)
            glDeleteVertexArrays(1, &vao_);
        vao_ = vbo_
             = ebo_
             = 0;
    }

private:
    StaticMesh() = default;

public:
    static Result<StaticMesh>
    create(
        std::span<const Vertex> vertices,
        std::span<const u32> indices,
        VertexLayout layout
    ){
        if(vertices.empty())
            return Err::crit("vertices must not be empty");
        if(indices.empty())
            return Err::crit("indices must not be empty");

        if(indices.size() > static_cast<usize>(INT32_MAX) ||
           vertices.size_bytes() > static_cast<usize>(PTRDIFF_MAX) ||
           indices.size_bytes() > static_cast<usize>(PTRDIFF_MAX))
            return Err::crit("mesh size is too large");

        StaticMesh mesh;

        glGenVertexArrays(1, &mesh.vao_);
        glGenBuffers(1, &mesh.vbo_);
        glGenBuffers(1, &mesh.ebo_);
        if(!mesh.vao_ || 
                !mesh.vbo_ || 
                !mesh.ebo_)
            return Err::crit("failed to allocate static mesh objects");

        glBindVertexArray(mesh.vao_);

        glBindBuffer(GL_ARRAY_BUFFER, 
                            mesh.vbo_);
        glBufferData(GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(vertices.size_bytes()),
                                                    vertices.data(),
                                                    GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 
                                    mesh.ebo_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(indices.size_bytes()),
                                                    indices.data(),
                                                    GL_STATIC_DRAW);

        configure_vert_attrib(layout);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

        mesh.idx_count_ = static_cast<GLsizei>(indices.size());
        return mesh;
    }

    ~StaticMesh(
        void
    ){ destroy(); }
    StaticMesh(
        const StaticMesh&
    ) = delete;
    StaticMesh& 
    operator=(
        const StaticMesh&
    ) = delete;
    StaticMesh(
        StaticMesh&& o
    ) noexcept: vao_(std::exchange(o.vao_, 
                                        0)),
                vbo_(std::exchange(o.vbo_, 
                                        0)),
                ebo_(std::exchange(o.ebo_, 
                                        0)),
                idx_count_(std::exchange(o.idx_count_, 
                                                    0)) {}
    StaticMesh&
    operator=(
        StaticMesh&& o
    ) noexcept {
        if(this != &o){
            destroy();
            vao_ = std::exchange(o.vao_, 
                                        0);
            vbo_ = std::exchange(o.vbo_, 
                                        0);
            ebo_ = std::exchange(o.ebo_, 
                                        0);
            idx_count_ = std::exchange(o.idx_count_, 
                                                0);
        }
        return *this;
    }

    void
    draw(
        void
    ) const {
        glBindVertexArray(vao_);
        glDrawElements(GL_TRIANGLES,
                        idx_count_,
                        GL_UNSIGNED_INT,
                                nullptr);
    }
};

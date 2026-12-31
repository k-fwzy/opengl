#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <span>
#include <cstddef>
#include <cstdint>
#include <utility>

#include "core_types.hpp"
#include "Error.hpp"

#include "Vertex.hpp"

using namespace core;
class
    DynamicMesh
{
private:
    u32 vao_{0},
        vbo_{0};
    usize capacity_{0},
            count_{0};
    GLenum primitive_{GL_TRIANGLES};

    void
    _destroy(
        void
    ) noexcept {
        if(vbo_)
            glDeleteBuffers(1, &vbo_);
        if(vao_)
            glDeleteVertexArrays(1, &vao_);
        vao_ = vbo_
             = 0;
    }

    DynamicMesh() = default;

public:
    static Result<DynamicMesh>
    create (
        usize capacity,
        VertexLayout layout,
        GLenum primitive = GL_TRIANGLES
    ){
        if(capacity == 0)
            return Err::crit("capacity must be > 0");

        if(capacity > static_cast<usize>(INT32_MAX) ||
           capacity > static_cast<usize>(PTRDIFF_MAX) / sizeof(Vertex))
            return Err::crit("capacity is too large: {}", 
                                                capacity);

        DynamicMesh mesh;
        mesh.capacity_ = capacity;
        mesh.primitive_ = primitive;

        glGenVertexArrays(1, &mesh.vao_);
        glGenBuffers(1, &mesh.vbo_);
        if(!mesh.vao_ || 
            !mesh.vbo_)
        {
            glBindVertexArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            return Err::crit("failed to allocate dynamic mesh objects");
        }

        glBindVertexArray(mesh.vao_);
        glBindBuffer(GL_ARRAY_BUFFER, 
                            mesh.vbo_);
        glBufferData(GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(capacity * sizeof(Vertex)),
                                                nullptr,
                                                GL_DYNAMIC_DRAW);
        configure_vert_attrib(layout);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 
                                    0);

        return mesh;
    }

    ~DynamicMesh(
        void
    ){ _destroy(); }

    DynamicMesh(
        const DynamicMesh&
    ) = delete;

    DynamicMesh&
    operator=(
        const DynamicMesh&
    ) = delete;

    DynamicMesh(
        DynamicMesh&& o
    ) noexcept : vao_(std::exchange(o.vao_,
                                        0)),
                    vbo_(std::exchange(o.vbo_,
                                            0)),
                    capacity_(std::exchange(o.capacity_,
                                                    0)),
                    count_(std::exchange(o.count_,
                                                0)),
                    primitive_(std::exchange(o.primitive_,
                                                GL_TRIANGLES))
    {}

    DynamicMesh&
    operator=(
        DynamicMesh&& o
    ) noexcept {
        if(this != &o){
            _destroy();
            vao_ =
                std::exchange(o.vao_,
                                    0);
            vbo_ =
                std::exchange(o.vbo_,
                                    0);
            capacity_ =
                std::exchange(o.capacity_,
                                        0);
            count_ =
                std::exchange(o.count_,
                                    0);
            primitive_ =
                std::exchange(o.primitive_,
                                GL_TRIANGLES);
        }
        return *this;
    }

    core::Result<void>
    update(
        std::span<const Vertex> vertices
    ){
        if(vertices.size() > capacity_)
            return Err::err("update exceeds capacity");

        count_ = vertices.size();

        glBindBuffer(GL_ARRAY_BUFFER,
                                vbo_);
        glBufferSubData(GL_ARRAY_BUFFER,
                            0,
                        static_cast<GLsizeiptr>(vertices.size_bytes()),
                        vertices.data());
        glBindBuffer(GL_ARRAY_BUFFER,
                        0);
        return {};
    }

    void
    draw(
        void
    ) const {
        if(count_ == 0)
            return;
        glBindVertexArray(vao_);
        glDrawArrays(primitive_,
                                0,
                static_cast<isize>(count_));
        glBindVertexArray(0);
    }

    usize
    capacity(
        void
    ) const noexcept {
        return capacity_;
    }

    usize
    count(
        void
    ) const noexcept {
        return count_;
    }
};

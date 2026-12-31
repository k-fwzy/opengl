#pragma once

#include <glm/glm.hpp>
#include "Shader.hpp"
#include "StaticMesh.hpp"

class
    Renderer 
{
private:
    glm::mat4 view_proj_{1.f};
public:
    void
    begin_frame(
        i32 fb_width,
        i32 fb_height
    ){
        glViewport(0,
                    0,
                fb_width,
                fb_height);
        glEnable(GL_DEPTH_TEST);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void
    end_frame(
        void
    ){ glBindVertexArray(0);
            glUseProgram(0); }

    void
    draw(
        Shader& shader,
        const StaticMesh& mesh,
        const glm::mat4& mvp
    ){ shader.set_mat4("uMVP",
                        mvp);
        mesh.draw(); }

    void
    set_view_proj(
        const glm::mat4& vp
    ){ view_proj_ = vp; }
};

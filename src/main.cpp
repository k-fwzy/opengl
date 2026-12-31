#include <glm/glm.hpp> /* https://github.com/g-truc/glm */
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>  /* https://github.com/dav1dde/glad */
#include <GLFW/glfw3.h> /* https://github.com/glfw/glfw */

#include <cmath>
#include <utility>

#include "Error.hpp"
#include "Window.hpp"
#include "Shader.hpp"
#include "Text.hpp"
#include "DynamicMesh.hpp"
#include "StaticMesh.hpp"
#include "Renderer.hpp"
#include "Physics.hpp"

static Vec<Vertex> sphere_verts;
static Vec<u32> sphere_idx;
static void
sphere(
    f32 radius = 1.f
){
    sphere_verts.clear();
    sphere_idx.clear();
    int stacks = 16, 
        slices = 32;

    for(i32 i = 0; i <= stacks; ++i){
        f32 phi = glm::pi<f32>() * (f32)i / stacks;
        f32 y   = std::cos(phi)  * radius;
        f32 r   = std::sin(phi)  * radius;

        for(i32 j = 0; j <= slices; ++j){
            f32 theta = 2 * glm::pi<f32>() * (f32)j / slices;
            f32 x     = std::cos(theta) * r;
            f32 z     = std::sin(theta) * r;
            
            sphere_verts.push_back({
                { x, y, z }, {
                    0.5f + 0.5f * (x / radius),
                    0.5f + 0.5f * (y / radius),
                    0.5f + 0.5f * (z / radius),
                }
            });
        }
    }

    for(i32 i = 0; i < stacks; ++i){
        for(i32 j = 0; j < slices; ++j){
            u32 a = i * (slices + 1) + j;
            u32 b = (i + 1) * (slices + 1) + j;

            if(i != 0) 
                sphere_idx.insert(sphere_idx.end(), 
                                    { a, b, a + 1 });

            if(i != stacks - 1) 
                sphere_idx.insert(sphere_idx.end(), 
                                    { b, b + 1, a + 1 });
        }
    }
}

template<typename T>
static const Result<T>
run(
    void
){
    sphere();

    Result<Window> window_result =
        Window::create("hi",
                        1280,
                        720);
    if(!window_result)
        return window_result.error();
    const Window win =
        std::move(window_result).value();

    win.make_ctx_curr();
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return Err::crit("glad failed to load");

    if(!gltInit())
        return Err::crit("gltInit failed");

    Result<Shader> shader_result =
        Shader::create("default.vert",
                        "default.frag");
    if(!shader_result)
        return shader_result.error();
    Shader shader =
        std::move(shader_result).value();

    auto sphere_result =
        StaticMesh::create(sphere_verts,
                           sphere_idx,
                           default_layout());
    if(!sphere_result)
        return sphere_result.error();
    StaticMesh sphere =
        std::move(sphere_result).value();

    Renderer renderer;

    glm::mat4 sphere_model =
        glm::mat4(1.f);

    constexpr f32 G = 9.81f;
    f32 init_vel = 0.f,
        mass = 2.0f;

    while(!win.should_close()){
        glfwPollEvents();

        i32 fb_w = 0,
            fb_h = 0;
        glfwGetFramebufferSize(win.handle(),
                                        &fb_w,
                                        &fb_h);
        renderer.begin_frame(fb_w,
                            fb_h);
        const f32 aspect =
            fb_h > 0
                ? static_cast<f32>(fb_w) /
                    static_cast<f32>(fb_h)
                : 1.0f,
            fovy = glm::radians<f32>(70.f),
            near = .1f,
            far = 100.f;

        glm::mat4 proj =
            glm::perspective(fovy,
                                aspect,
                                near,
                                far);
        glm::mat4 view = 
            glm::lookAt(glm::vec3(8.0f,  5.0f, 5.0f),
                        glm::vec3(0.0f, -2.0f, 0.0f),
                        glm::vec3(0.0f,  1.0f, 0.0f));
        const f32 t =
            static_cast<f32>(glfwGetTime());
        
        f32 y = init_vel * t - 0.5f * G * t * t;
        sphere_model = glm::translate(glm::mat4(1.f), 
                                        { 0.f, y, 0.f });

        shader.use();

        glm::mat4 sphere_mvp = proj * view * sphere_model;
        renderer.draw(shader, 
                        sphere,
                    sphere_mvp);

        renderer.end_frame();
        win.swap_buf();
    }

    return 0;
}

int
main(
    void
){
    const auto result = run<int>();
    if(!result)
        std::println("[{}]: {}",
                    to_string(result.error()
                                    .level), 
                                result.error()
                                      .msg);
    return result 
            ? result.value() 
            : -1;
}

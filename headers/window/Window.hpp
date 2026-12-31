#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "core_types.hpp"
#include "Error.hpp"

using namespace core;

struct
GLFWWindowDeleter {
    void
    operator()(
        GLFWwindow* w
    ) const { if(w)
                glfwDestroyWindow(w); }
};

class
Window {
private:
    str name;
    u16 width,
        height;
    Box<GLFWwindow,
        GLFWWindowDeleter> window;
    bool owns_glfw = false;
    static constexpr u16
        min_size = 1,
        max_size = INT16_MAX;

    static constexpr bool
    _win_size_ok(
        const u16 width,
        const u16 height
    ) noexcept { return (width >= min_size &&
                            width <= max_size) &&
                        (height >= min_size &&
                            height <= max_size); }

    Window(
        str win_name,
        const u16 win_width,
        const u16 win_height,
        Box<GLFWwindow,
            GLFWWindowDeleter> raw
    ): name(std::move(win_name)),
        width(win_width),
        height(win_height),
        window(std::move(raw)),
        owns_glfw(true) {}

public:
    static Result<Window>
    create(
        const str& win_name,
        const u16 width,
        const u16 height
    ){
        if(!_win_size_ok(width,
                        height))
            return Err::crit("invalid window size {}, {}",
                                                    width,
                                                    height);

        if(!glfwInit())
            return Err::crit("glfwInit failed");

        glfwWindowHint(GLFW_SAMPLES,
                                4); //4x antialiasing
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,
                                                3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,
                                                3);
        glfwWindowHint(GLFW_OPENGL_PROFILE,
                        GLFW_OPENGL_CORE_PROFILE);
        #ifdef __APPLE__
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT,
                                    GL_TRUE);
        #endif

        GLFWmonitor* monitor = nullptr;
        GLFWwindow* share = nullptr;
        GLFWwindow* raw =
            glfwCreateWindow(width,
                            height,
                            win_name.c_str(),
                                        monitor,
                                        share);
        if(!raw){
            glfwTerminate();
            return Err::crit("glfwCreateWindow failed");
        }

        Box<GLFWwindow, 
            GLFWWindowDeleter> raw_owner(raw);
        return Window(win_name, 
                        width,
                        height,
                    std::move(raw_owner));
    }

    ~Window() {
        window.reset();
        if(owns_glfw)
            glfwTerminate();
    }

    Window(
        Window&& other
    ) noexcept: name(std::move(other.name)),
                width(other.width),
                height(other.height),
                window(std::move(other.window)),
                owns_glfw(std::exchange(other.owns_glfw, 
                                                false)) {}
    Window(
        const Window&
    ) = delete;
    Window&
    operator=(
        const Window&
    ) = delete;
    Window& 
    operator=(
        Window&&
    ) = delete;

    bool
    should_close(
        void
    ) const {
        return glfwWindowShouldClose(window.get());
    }

    void
    swap_buf(
        void
    ) const { glfwSwapBuffers(window.get());}

    void
    make_ctx_curr(
        void
    ) const {
        glfwMakeContextCurrent(window.get());
    }

    void
    clear_screen(
        void
    ){  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT); }

    Vec<u16>
    get_size(
        void
    ){
        u16 width = 0,
            height = 0;
        glfwGetWindowSize(window.get(),
                            (int*)&width,
                            (int*)&height);
        return { width,
                 height };
    }

    u16
    get_height(
        void
    ){
       u16 height = 0;
        glfwGetWindowSize(window.get(),
                            nullptr,
                            (int*)&height);
        return height;
    }

    u16
    get_width(
        void
    ){
        u16 width = 0;
        glfwGetWindowSize(window.get(),
                            (int*)&width,
                            nullptr);
        return width;
    }

    Result<void>
    set_size(
        const u16 width,
        const u16 height
    ){
        if(!_win_size_ok(width, 
                        height))
            return Err::crit("invalid window size {}, {}",
                                                    width,
                                                    height);
        glfwSetWindowSize(window.get(),
                                width,
                                height);
        this->width = width;
        this->height = height;
    }

    Result<void>
    set_width(
        const u16 width
    ){ return set_size(width,  
                        this->height); }

    Result<void>
    set_height(
        const u16 height
    ){ return set_size(this->width,
                        height); }

    GLFWwindow*
    handle(
        void
    ) const noexcept {
        return window.get();
    }
};

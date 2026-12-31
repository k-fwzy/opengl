#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <unordered_map>
#include <filesystem>
#include <utility>
#include <system_error>

#include "core_types.hpp"
#include "Error.hpp"
#include "Io.hpp"

namespace fs = std::filesystem;
using namespace core;

class
    Shader
{
private:
    GLuint program_{0};
    HashMap<str,
            GLint> uniform_cache_;

    void
    destroy(
        void
    ) noexcept {
        if(program_)
            glDeleteProgram(program_);
        program_ = 0;
        uniform_cache_.clear();
    }

    GLint
    _uniform_location(
        const str& name
    ){
        str key(name);
        auto it = uniform_cache_.find(key);
        if(it != uniform_cache_.end())
            return it->second;

        GLint location =
            glGetUniformLocation(program_,
                                key.c_str());
        uniform_cache_.emplace(std::move(key),
                                    location);
        return location;
    }

    static Result<GLuint>
    _compile_stage(
        GLenum type,
        const str& src
    ){
        GLuint shader = glCreateShader(type);
        if(!shader)
            return Err::crit("failed to create shader object");

        const char* p = src.data();
        GLint len =
            static_cast<GLint>(src.size());
        glShaderSource(shader,
                            1,
                            &p,
                            &len);
        glCompileShader(shader);

        GLint ok = GL_FALSE;
        glGetShaderiv(shader,
                    GL_COMPILE_STATUS,
                                    &ok);
        if(!ok){
            char log[1024] = {};
            glGetShaderInfoLog(shader,
                                sizeof(log),
                                    nullptr,
                                        log);
            glDeleteShader(shader);
            return Err::crit("shader compilation failure:\n{}",
                                                            log);
        }

        return shader;
    }

    static Result<Shader>
    _create_from_sources(
        const str& vertex_source,
        const str& fragment_source
    ){
        auto vertex_result =
            _compile_stage(GL_VERTEX_SHADER, 
                            vertex_source);
        if(!vertex_result)
            return vertex_result.error();

        auto fragment_result =
            _compile_stage(GL_FRAGMENT_SHADER, 
                            fragment_source);
        if(!fragment_result){
            glDeleteShader(*vertex_result);
            return fragment_result.error();
        }

        Shader shader;
        shader.program_ = glCreateProgram();
        if(!shader.program_){
            glDeleteShader(*vertex_result);
            glDeleteShader(*fragment_result);
            return Err::crit("failed to create shader program");
        }

        glAttachShader(shader.program_, 
                        *vertex_result);
        glAttachShader(shader.program_, 
                        *fragment_result);
        glLinkProgram(shader.program_);

        GLint ok = GL_FALSE;
        glGetProgramiv(shader.program_, 
                        GL_LINK_STATUS, 
                                    &ok);
        glDeleteShader(*vertex_result);
        glDeleteShader(*fragment_result);
        if(!ok){
            char log[1024] = {};
            glGetProgramInfoLog(shader.program_,
                                    sizeof(log),
                                        nullptr,
                                            log);
            return Err::crit("shader program linkage failure:\n{}",
                                                                log);
        }

        return shader;
    }

public:
    ~Shader(
        void
    ){ destroy(); }
    Shader() = default;

    static Result<Shader>
    create(
        const str& vertex,
        const str& fragment
    ){
        if(vertex.empty() ||
            fragment.empty())
        {
            return Err::crit("vertex or fragment file name not provided");
        }

        std::error_code ec;
        fs::path executable =
            fs::canonical("/proc/self/exe", ec);
        if(ec)
            return Err::crit("couldn't locate executable: {}",
                                                    ec.message());

        fs::path shader_dir =
            executable.parent_path() / "../resources/shaders";

        str vertex_file =
            (shader_dir / vertex).lexically_normal()
                                 .string();
        str fragment_file =
            (shader_dir / fragment).lexically_normal()
                                   .string();

        auto vertex_result =
            get_file_content(vertex_file);
        if(!vertex_result)
            return vertex_result.error();

        auto fragment_result =
            get_file_content(fragment_file);
        if(!fragment_result)
            return fragment_result.error();

        return _create_from_sources(vertex_result.value(), 
                                    fragment_result.value());
    }

    Shader(
        const Shader&
    ) = delete;
    Shader&
    operator=(
        const Shader&
    ) = delete;
    Shader(
        Shader&& o
    ) noexcept: program_(std::exchange(o.program_,
                                                0)),
                uniform_cache_(std::move(o.uniform_cache_))
    {}

    Shader&
    operator=(
        Shader&& o
    ) noexcept {
        if(this != &o){
            destroy();
            program_ =
                std::exchange(o.program_,
                                        0);
            uniform_cache_ =
                std::move(o.uniform_cache_);
        }
        return *this;
    }

    void
    use(
        void
    ) const {
        glUseProgram(program_);
    }

    GLuint
    id(
        void
    ) const noexcept {
        return program_;
    }

    void
    set_mat4(
        const str& name,
        const glm::mat4& m
    ){
        GLint location =
            _uniform_location(name);
        if(location >= 0)
            glUniformMatrix4fv(location,
                                    1,
                                GL_FALSE,
                            glm::value_ptr(m));
    }

    void
    set_vec3(
        const str& name,
        const glm::vec3& v
    ){
        GLint location =
            _uniform_location(name);
        if(location >= 0)
            glUniform3fv(location,
                                1,
                        glm::value_ptr(v));
    }

    void
    set_f(
        const str& name,
        const f32 val
    ){
        GLint location =
            _uniform_location(name);
        if(location >= 0)
            glUniform1f(location,
                            val);
    }
};

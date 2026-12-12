#include "Engine/include/Renderer/Shader.h"

#ifdef __EMSCRIPTEN__
    #include <GLES3/gl3.h>
#else
    #include <glad/glad.h>
#endif

#include <iostream>

namespace Midas {
    static unsigned int CompileShader(unsigned int type, const std::string& source) {
        unsigned int id = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);

        int result;
        glGetShaderiv(id, GL_COMPILE_STATUS, &result);
        if (result == GL_FALSE) {
            int length;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
            char* message = new char[length];
            glGetShaderInfoLog(id, length, &length, message);
            std::cerr << "[Midas Shader Error] ("
                      << (type == GL_VERTEX_SHADER ? "Vertex" : "Fragment")
                      << "): " << message << std::endl;
            delete[] message;
            glDeleteShader(id);
            return 0;
        }

        return id;
    }

    Shader::Shader(const std::string& vertexSrc, const std::string& fragmentSrc) {
        m_RendererID = glCreateProgram();
        unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexSrc);
        unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

        glAttachShader(m_RendererID, vs);
        glAttachShader(m_RendererID, fs);
        glLinkProgram(m_RendererID);
#ifndef __EMSCRIPTEN__
        glValidateProgram(m_RendererID);
#endif

        glDeleteShader(vs);
        glDeleteShader(fs);
    }

    Shader::~Shader() {
        if (m_RendererID != 0) {
            glDeleteProgram(m_RendererID);
        }
    }

    void Shader::Bind() const {
        glUseProgram(m_RendererID);
    }

    void Shader::Unbind() const {
        glUseProgram(0);
    }

    void Shader::SetInt(const std::string& name, int value) {
        int location = glGetUniformLocation(m_RendererID, name.c_str());
        glUniform1i(location, value);
    }

    void Shader::SetFloat(const std::string& name, float value) {
        int location = glGetUniformLocation(m_RendererID, name.c_str());
        glUniform1f(location, value);
    }

    void Shader::SetVec2(const std::string& name, float x, float y) {
        int location = glGetUniformLocation(m_RendererID, name.c_str());
        glUniform2f(location, x, y);
    }

    void Shader::SetVec4(const std::string& name, float x, float y, float z, float w) {
        int location = glGetUniformLocation(m_RendererID, name.c_str());
        glUniform4f(location, x, y, z, w);
    }
}
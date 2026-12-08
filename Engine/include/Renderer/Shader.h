#pragma once
#include <string>

namespace Midas {
    class Shader {
    private:
        unsigned int m_RendererID = 0;

    public:
        Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
        ~Shader();

        void Bind() const;
        void Unbind() const;

        void SetInt(const std::string& name, int value);
        void SetFloat(const std::string& name, float value);
        void SetVec2(const std::string& name, float x, float y);
        void SetVec4(const std::string& name, float x, float y, float z, float w);
    };
}
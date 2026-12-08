#pragma once
#include <string>

namespace Midas {
    class Texture {
    private:
        std::string m_FilePath;
        unsigned int m_RendererID = 0;
        int m_Width = 0, m_Height = 0, m_BPP = 0;
    public:
        Texture() = default;
        Texture(const std::string& path);
        ~Texture();

        void Bind(unsigned int slot = 0) const;
        void Unbind() const;

        inline int GetWidth() const { return m_Width; }
        inline int GetHeight() const { return m_Height; }
        inline unsigned int GetID() const { return m_RendererID; }
    };
}
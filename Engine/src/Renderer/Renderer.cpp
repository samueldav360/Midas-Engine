#include "Engine/include/Renderer/Renderer2D.h"
#include "Engine/include/Renderer/Shader.h"

#ifdef __EMSCRIPTEN__
    #include <GLES3/gl3.h>
#else
    #include <glad/glad.h>
#endif

namespace Midas {

    struct Renderer2DData {
        unsigned int QuadVAO = 0;
        unsigned int QuadVBO = 0;
        unsigned int QuadEBO = 0;
        unsigned int WhiteTexture = 0;
        Shader* TextureShader = nullptr;
        float ScreenWidth = 800.0f;
        float ScreenHeight = 600.0f;
    };

    static Renderer2DData s_Data;

    void Renderer2D::Init(float screenWidth, float screenHeight) {
        s_Data.ScreenWidth = screenWidth;
        s_Data.ScreenHeight = screenHeight;

        float vertices[] = {
            0.0f, 0.0f,  0.0f, 1.0f,
            1.0f, 0.0f,  1.0f, 1.0f,
            1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  0.0f, 0.0f
        };

        unsigned int indices[] = {
            0, 1, 2,
            2, 3, 0
        };

        glGenVertexArrays(1, &s_Data.QuadVAO);
        glBindVertexArray(s_Data.QuadVAO);

        glGenBuffers(1, &s_Data.QuadVBO);
        glBindBuffer(GL_ARRAY_BUFFER, s_Data.QuadVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glGenBuffers(1, &s_Data.QuadEBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_Data.QuadEBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

        glBindVertexArray(0);

        glGenTextures(1, &s_Data.WhiteTexture);
        glBindTexture(GL_TEXTURE_2D, s_Data.WhiteTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        unsigned int whiteData = 0xffffffff;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &whiteData);

#ifdef __EMSCRIPTEN__
        const std::string vertexHeader = "#version 300 es\nprecision mediump float;\n";
        const std::string fragmentHeader = "#version 300 es\nprecision mediump float;\n";
#else
        const std::string vertexHeader = "#version 330 core\n";
        const std::string fragmentHeader = "#version 330 core\n";
#endif

        const std::string vertexSrc = vertexHeader + R"(
            layout (location = 0) in vec2 aPos;
            layout (location = 1) in vec2 aTexCoord;

            out vec2 vTexCoord;

            uniform vec2 uPosition;
            uniform vec2 uSize;
            uniform vec2 uScreenSize;
            uniform vec2 uCameraPos;
            uniform float uZoom;
            uniform vec2 uUVMin;
            uniform vec2 uUVMax;
            uniform float uRotation;

            void main() {
                vec2 localPos = (aPos - 0.5) * uSize;
                float c = cos(uRotation);
                float s = sin(uRotation);
                vec2 rotatedPos = vec2(
                    localPos.x * c - localPos.y * s,
                    localPos.x * s + localPos.y * c
                );
                vec2 worldPos = ((rotatedPos + uSize * 0.5 + uPosition) - uCameraPos) * uZoom;
                vec2 ndc = (worldPos / uScreenSize) * 2.0 - 1.0;
                gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
                vTexCoord = mix(uUVMin, uUVMax, aTexCoord);
            }
        )";

        const std::string fragmentSrc = fragmentHeader + R"(
            in vec2 vTexCoord;
            out vec4 FragColor;

            uniform sampler2D uTexture;
            uniform vec4 uColor;

            void main() {
                FragColor = texture(uTexture, vTexCoord) * uColor;
            }
        )";

        s_Data.TextureShader = new Shader(vertexSrc, fragmentSrc);
        s_Data.TextureShader->Bind();
        s_Data.TextureShader->SetInt("uTexture", 0);

        s_Data.TextureShader->SetVec2("uCameraPos", 0.0f, 0.0f);
        s_Data.TextureShader->SetFloat("uZoom", 1.0f);
    }

    void Renderer2D::Shutdown() {
        glDeleteVertexArrays(1, &s_Data.QuadVAO);
        glDeleteBuffers(1, &s_Data.QuadVBO);
        glDeleteBuffers(1, &s_Data.QuadEBO);
        glDeleteTextures(1, &s_Data.WhiteTexture);
        delete s_Data.TextureShader;
        s_Data.TextureShader = nullptr;
    }

    void Renderer2D::Clear(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer2D::BeginScene(const Camera2D& camera) {
        s_Data.TextureShader->Bind();
        s_Data.TextureShader->SetVec2("uCameraPos", camera.posicion.x, camera.posicion.y);
        s_Data.TextureShader->SetFloat("uZoom", camera.zoom);
    }

    void Renderer2D::DrawQuad(const vec2& position, const vec2& size, const Texture& texture, const Color& tint, float rotation) {
        DrawQuad(position, size, texture, { 0.0f, 0.0f }, { 1.0f, 1.0f }, tint, rotation);
    }

    void Renderer2D::DrawQuad(const vec2& position, const vec2& size, const Texture& texture, const vec2& uvMin, const vec2& uvMax, const Color& tint, float rotation) {
        s_Data.TextureShader->Bind();
        s_Data.TextureShader->SetVec2("uPosition", position.x, position.y);
        s_Data.TextureShader->SetVec2("uSize", size.x, size.y);
        s_Data.TextureShader->SetVec2("uScreenSize", s_Data.ScreenWidth, s_Data.ScreenHeight);
        s_Data.TextureShader->SetVec2("uUVMin", uvMin.x, uvMin.y);
        s_Data.TextureShader->SetVec2("uUVMax", uvMax.x, uvMax.y);
        s_Data.TextureShader->SetVec4("uColor", tint.r, tint.g, tint.b, tint.a);
        s_Data.TextureShader->SetFloat("uRotation", rotation);

        texture.Bind(0);

        glBindVertexArray(s_Data.QuadVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }

    void Renderer2D::DrawQuad(const vec2& position, const vec2& size, const Color& color, float rotation) {
        s_Data.TextureShader->Bind();
        s_Data.TextureShader->SetVec2("uPosition", position.x, position.y);
        s_Data.TextureShader->SetVec2("uSize", size.x, size.y);
        s_Data.TextureShader->SetVec2("uScreenSize", s_Data.ScreenWidth, s_Data.ScreenHeight);
        s_Data.TextureShader->SetVec2("uUVMin", 0.0f, 0.0f);
        s_Data.TextureShader->SetVec2("uUVMax", 1.0f, 1.0f);
        s_Data.TextureShader->SetVec4("uColor", color.r, color.g, color.b, color.a);
        s_Data.TextureShader->SetFloat("uRotation", rotation); 

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, s_Data.WhiteTexture);

        glBindVertexArray(s_Data.QuadVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }
}
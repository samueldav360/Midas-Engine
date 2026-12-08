#pragma once
#include "Core/Math.h"
#include "Renderer/Texture.h"
#include "Renderer/Camera2D.h"

namespace Midas {
    struct Color {
        float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
    };

    class Renderer2D {
    public:
        static void Init(float screenWidth = 800.0f, float screenHeight = 600.0f);
        static void Shutdown();

        static void Clear(float r = 0.1f, float g = 0.1f, float b = 0.15f, float a = 1.0f);
        static void BeginScene(const Camera2D& camera);

        static void DrawQuad(const vec2& position, const vec2& size, const Texture& texture, const Color& tint = {1.0f, 1.0f, 1.0f, 1.0f}, float rotation = 0.0f);
        static void DrawQuad(const vec2& position, const vec2& size, const Texture& texture, const vec2& uvMin, const vec2& uvMax, const Color& tint = {1.0f, 1.0f, 1.0f, 1.0f}, float rotation = 0.0f);
        static void DrawQuad(const vec2& position, const vec2& size, const Color& color, float rotation = 0.0f);
    };
}
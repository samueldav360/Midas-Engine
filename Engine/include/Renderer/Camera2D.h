#pragma once
#include "Core/Math.h"

namespace Midas {
    class Camera2D {
    public:
        vec2 posicion = { 0.0f, 0.0f };
        float zoom = 1.0f;

        Camera2D() = default;
        Camera2D(const vec2& pos, float zoomLevel = 1.0f)
            : posicion(pos), zoom(zoomLevel) {}

        void Follow(const vec2& targetPos, float screenWidth, float screenHeight);
    };
}
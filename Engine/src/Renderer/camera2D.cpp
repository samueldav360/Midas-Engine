#include "Engine/include/Renderer/Camera2D.h"
namespace Midas {
    void Camera2D::Follow(const vec2& targetPos, float screenWidth, float screenHeight) {
        posicion.x = targetPos.x - (screenWidth * 0.5f) / zoom;
        posicion.y = targetPos.y - (screenHeight * 0.5f) / zoom;
    }
}
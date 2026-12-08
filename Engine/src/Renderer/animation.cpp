#include "Engine/include/Renderer/Animation.h"

namespace Midas {
    Animation::Animation(int totalFrames, int columns, int rows, float fps, bool loop)
        : totalFrames(totalFrames), columns(columns), rows(rows), loop(loop) {
        frameDuration = (fps > 0.0f) ? (1.0f / fps) : 0.1f;
    }

    void Animation::Update(float deltaTime) {
        if (totalFrames <= 1) return;

        timer += deltaTime;
        if (timer >= frameDuration) {
            timer -= frameDuration;
            currentFrame++;

            if (currentFrame >= totalFrames) {
                currentFrame = loop ? 0 : (totalFrames - 1);
            }
        }
    }

    void Animation::Reset() {
        currentFrame = 0;
        timer = 0.0f;
    }

    void Animation::GetCurrentUVs(vec2& uvMin, vec2& uvMax) const {
        float frameWidth = 1.0f / static_cast<float>(columns);
        float frameHeight = 1.0f / static_cast<float>(rows);

        int col = currentFrame % columns;
        int row = currentFrame / columns;

        uvMin.x = col * frameWidth;
        uvMax.x = uvMin.x + frameWidth;

        uvMax.y = 1.0f - (row * frameHeight);
        uvMin.y = uvMax.y - frameHeight;
    }
}
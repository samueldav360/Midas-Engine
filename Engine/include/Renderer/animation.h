#pragma once
#include "Core/Math.h"

namespace Midas {
    class Animation {
    private:
        int totalFrames = 1;
        int columns = 1;
        int rows = 1;
        int currentFrame = 0;
        float frameDuration = 0.1f;
        float timer = 0.0f;
        bool loop = true;

    public:
        Animation() = default;
        Animation(int totalFrames, int columns, int rows, float fps, bool loop = true);

        void Update(float deltaTime);
        void Reset();

        void GetCurrentUVs(vec2& uvMin, vec2& uvMax) const;
    };
}

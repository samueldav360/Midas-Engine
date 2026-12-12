#pragma once
#include "Core/Math.h"
struct GLFWwindow;

namespace Midas {
    class Application {
    public:
        Application(int width, int height, const char* title);
        virtual ~Application();

        void Run();
        void Step();

        virtual void OnStart() {}
        virtual void OnUpdate(float deltaTime) {}

    private:
        GLFWwindow* m_Window = nullptr;
        bool m_Running = true;
        float m_UltimoFrame = 0.0f;
    };
}
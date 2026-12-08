#include "Engine/include/Core/Application.h"
#include "Engine/include/Renderer/Renderer2D.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace Midas {
    Application::Application(int width, int height, const char* title) {
        if (!glfwInit()) {
            std::cerr << "Error al iniciar GLFW\n";
            return;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        m_Window = glfwCreateWindow(width, height, title, nullptr, nullptr);
        glfwMakeContextCurrent(m_Window);

        if (!gladLoadGL()) {
            std::cerr << "Error al iniciar GLAD\n";
            return;
        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    Application::~Application() {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
        }
        glfwTerminate();
    }

    void Application::Run() {
        Renderer2D::Init();
        OnStart();

        float ultimoFrame = 0.0f;
        while (m_Running && !glfwWindowShouldClose(m_Window)) {
            float frameActual = static_cast<float>(glfwGetTime());
            float deltaTime = frameActual - ultimoFrame;
            ultimoFrame = frameActual;

            OnUpdate(deltaTime);

            glfwSwapBuffers(m_Window);
            glfwPollEvents();
        }

        Renderer2D::Shutdown();
    }
}
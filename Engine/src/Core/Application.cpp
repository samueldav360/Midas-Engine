#include "Engine/include/Core/Application.h"
#include "Engine/include/Renderer/Renderer2D.h"
#include "Core/Audio.h"

#ifdef __EMSCRIPTEN__
    #include <GLES3/gl3.h>
    #include <emscripten.h>
#else
    #include <glad/glad.h>
#endif

#include <GLFW/glfw3.h>
#include <iostream>

namespace Midas {
#ifdef __EMSCRIPTEN__
    static void MainLoopWeb(void* arg) {
        static_cast<Application*>(arg)->Step();
    }
#endif

    Application::Application(int width, int height, const char* title) {
        if (!glfwInit()) {
            std::cerr << "Error al iniciar GLFW\n";
            return;
        }

#ifdef __EMSCRIPTEN__
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
        glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#else
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
#endif

        m_Window = glfwCreateWindow(width, height, title, nullptr, nullptr);
        glfwMakeContextCurrent(m_Window);

#ifndef __EMSCRIPTEN__
        if (!gladLoadGL()) {
            std::cerr << "Error al iniciar GLAD\n";
            return;
        }
#endif

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    Application::~Application() {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
        }
        glfwTerminate();
    }

    void Application::Step() {
        float frameActual = static_cast<float>(glfwGetTime());
        float deltaTime = frameActual - m_UltimoFrame;
        m_UltimoFrame = frameActual;

        OnUpdate(deltaTime);

        glfwSwapBuffers(m_Window);
        glfwPollEvents();
    }

    void Application::Run() {
        Renderer2D::Init();
        Audio::Init();
        OnStart();

        m_UltimoFrame = static_cast<float>(glfwGetTime());

#ifdef __EMSCRIPTEN__
        emscripten_set_main_loop_arg(MainLoopWeb, this, 0, 1);
#else
        while (m_Running && !glfwWindowShouldClose(m_Window)) {
            Step();
        }

        Renderer2D::Shutdown();
        Audio::Shutdown();
#endif
    }
}
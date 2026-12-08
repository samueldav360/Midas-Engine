#include "Engine/include/Core/Input.h"
#include <GLFW/glfw3.h>

namespace Midas {
    bool Input::IsKeyPressed(Key key) {
        GLFWwindow* window = glfwGetCurrentContext();
        int state = glfwGetKey(window, static_cast<int>(key));
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }

    bool Input::IsMouseButtonPressed(int button) {
        GLFWwindow* window = glfwGetCurrentContext();
        int state = glfwGetMouseButton(window, button);
        return state == GLFW_PRESS;
    }

    vec2 Input::GetMousePosition() {
        GLFWwindow* window = glfwGetCurrentContext();
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        return { static_cast<float>(xpos), static_cast<float>(ypos) };
    }

    float Input::GetMouseX() {
        return GetMousePosition().x;
    }

    float Input::GetMouseY() {
        return GetMousePosition().y;
    }
}
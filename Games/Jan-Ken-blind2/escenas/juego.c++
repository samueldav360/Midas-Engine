#pragma once
#include "Midas.h"
#include <GLFW/glfw3.h>
#include <functional>

class EscenaMenu : public Midas::Scene {
private:
    Midas::Texture* spriteInicio = nullptr;
    std::function<void()> onJugar;
    bool clickAnterior = false;

    Midas::vec2 posBotonJugar = { 530.0f, 250.0f };
    Midas::vec2 tamBotonJugar = { 170.0f, 70.0f };

    bool PuntoEnRectangulo(Midas::vec2 punto, Midas::vec2 pos, Midas::vec2 tam) {
        return punto.x >= pos.x && punto.x <= pos.x + tam.x &&
               punto.y >= pos.y && punto.y <= pos.y + tam.y;
    }

public:
    EscenaMenu(std::function<void()> callbackJugar)
        : onJugar(callbackJugar) {}

    void OnLoad() override {
        spriteInicio = new Midas::Texture("../Games/Sandbox/assets/inicio.png");
    }

    void OnUpdate(float deltaTime) override {
        bool clickActual = Midas::Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        bool clickNuevo = clickActual && !clickAnterior;
        clickAnterior = clickActual;

        Midas::vec2 mousePos = Midas::Input::GetMousePosition();

        if ((clickNuevo && PuntoEnRectangulo(mousePos, posBotonJugar, tamBotonJugar)) ||
            Midas::Input::IsKeyPressed(Midas::Key::Enter)) {
            onJugar();
        }
    }

    void OnRender() override {
        Midas::Renderer2D::Clear(0.12f, 0.12f, 0.18f, 1.0f);
        Midas::Renderer2D::BeginScene(camera);

        if (spriteInicio) {
            Midas::Renderer2D::DrawQuad({ 0.0f, 0.0f }, { 800.0f, 600.0f }, *spriteInicio, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f);
        }

    }

    void OnUnload() override {
        delete spriteInicio;
        spriteInicio = nullptr;
    }
};

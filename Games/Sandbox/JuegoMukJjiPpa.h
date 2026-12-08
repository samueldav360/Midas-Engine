#pragma once
#include "Midas.h"
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdlib>
#include <functional>

enum class Jugada { Ninguna, Piedra, Papel, Tijera };

enum class EstadoJuego {
    EsperandoInput,
    ConteoRegresivo,
    MostrandoManos,
    FinPartida
};

class JuegoMukJjiPpa : public Midas::Scene {
private:
    std::function<void()> onVolverMenu;

    Midas::Texture* texRojo = nullptr;
    Midas::Texture* texAzul = nullptr;
    Midas::Texture* texAmarillo = nullptr;

    Midas::Entity* manoJugador = nullptr;
    Midas::Entity* manoCPU = nullptr;
    Midas::Entity* indicadorAtacante = nullptr;

    Midas::Entity* btnPiedra = nullptr;
    Midas::Entity* btnPapel = nullptr;
    Midas::Entity* btnTijera = nullptr;

    EstadoJuego estado = EstadoJuego::EsperandoInput;
    Jugada jugadaJugador = Jugada::Ninguna;
    Jugada jugadaCPU = Jugada::Ninguna;

    bool hayAtacante = false;
    bool jugadorEsAtacante = false;
    bool ganoJugador = false;

    float timer = 0.0f;
    bool clickAnterior = false;

    bool PuntoEnCirculo(Midas::vec2 punto, Midas::vec2 pos, Midas::vec2 tam) {
        float radio = tam.x * 0.5f;
        float centroX = pos.x + radio;
        float centroY = pos.y + (tam.y * 0.5f);
        float dx = punto.x - centroX;
        float dy = punto.y - centroY;
        return (dx * dx + dy * dy) <= (radio * radio);
    }

    Midas::Color ColorDeJugada(Jugada j) {
        switch (j) {
            case Jugada::Piedra: return { 0.85f, 0.30f, 0.30f, 1.0f };
            case Jugada::Papel:  return { 0.25f, 0.65f, 0.90f, 1.0f };
            case Jugada::Tijera: return { 0.95f, 0.80f, 0.20f, 1.0f };
            default:             return { 0.50f, 0.50f, 0.55f, 1.0f };
        }
    }

    int EvaluarRonda(Jugada a, Jugada b) {
        if (a == b) return 0;
        if ((a == Jugada::Piedra && b == Jugada::Tijera) ||
            (a == Jugada::Papel  && b == Jugada::Piedra) ||
            (a == Jugada::Tijera && b == Jugada::Papel)) {
            return 1;
        }
        return 2;
    }

    Jugada ElegirJugadaCPU() {
        int r = std::rand() % 3;
        if (r == 0) return Jugada::Piedra;
        if (r == 1) return Jugada::Papel;
        return Jugada::Tijera;
    }

    void ReiniciarPartida() {
        estado = EstadoJuego::EsperandoInput;
        jugadaJugador = Jugada::Ninguna;
        jugadaCPU = Jugada::Ninguna;
        hayAtacante = false;
        jugadorEsAtacante = false;
        manoJugador->rotacion = 0.0f;
        manoCPU->rotacion = 0.0f;
    }

public:
    JuegoMukJjiPpa(std::function<void()> callbackMenu = nullptr)
        : onVolverMenu(callbackMenu) {}

    void OnLoad() override {
        texRojo     = new Midas::Texture("../Games/Sandbox/assets/rojo.png");
        texAzul     = new Midas::Texture("../Games/Sandbox/assets/azul.png");
        texAmarillo = new Midas::Texture("../Games/Sandbox/assets/verde.png");

        manoJugador = new Midas::Entity();
        manoJugador->posicion = { 180.0f, 220.0f };
        manoJugador->tamanoSprite = { 120.0f, 120.0f };
        manoJugador->esEstatico = true;
        manoJugador->esSolido = false;
        entityManager.AddEntity(manoJugador);

        manoCPU = new Midas::Entity();
        manoCPU->posicion = { 500.0f, 220.0f };
        manoCPU->tamanoSprite = { 120.0f, 120.0f };
        manoCPU->esEstatico = true;
        manoCPU->esSolido = false;
        entityManager.AddEntity(manoCPU);

        indicadorAtacante = new Midas::Entity();
        indicadorAtacante->posicion = { 180.0f, 175.0f };
        indicadorAtacante->tamanoSprite = { 120.0f, 20.0f };
        indicadorAtacante->esEstatico = true;
        indicadorAtacante->esSolido = false;
        entityManager.AddEntity(indicadorAtacante);

        btnPiedra = new Midas::Entity();
        btnPiedra->posicion = { 190.0f, 440.0f };
        btnPiedra->tamanoSprite = { 100.0f, 100.0f };
        btnPiedra->esEstatico = true;
        btnPiedra->esSolido = false;
        entityManager.AddEntity(btnPiedra);

        btnPapel = new Midas::Entity();
        btnPapel->posicion = { 350.0f, 440.0f };
        btnPapel->tamanoSprite = { 100.0f, 100.0f };
        btnPapel->esEstatico = true;
        btnPapel->esSolido = false;
        entityManager.AddEntity(btnPapel);

        btnTijera = new Midas::Entity();
        btnTijera->posicion = { 510.0f, 440.0f };
        btnTijera->tamanoSprite = { 100.0f, 100.0f };
        btnTijera->esEstatico = true;
        btnTijera->esSolido = false;
        entityManager.AddEntity(btnTijera);
    }

    void OnUpdate(float deltaTime) override {
        if (onVolverMenu && Midas::Input::IsKeyPressed(Midas::Key::Escape)) {
            onVolverMenu();
            return;
        }

        bool clickActual = Midas::Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        bool clickNuevo = clickActual && !clickAnterior;
        clickAnterior = clickActual;

        Midas::vec2 mousePos = Midas::Input::GetMousePosition();

        switch (estado) {
            case EstadoJuego::EsperandoInput: {
                if (clickNuevo) {
                    Jugada elegida = Jugada::Ninguna;
                    if (PuntoEnCirculo(mousePos, btnPiedra->posicion, btnPiedra->tamanoSprite)) elegida = Jugada::Piedra;
                    if (PuntoEnCirculo(mousePos, btnPapel->posicion, btnPapel->tamanoSprite))   elegida = Jugada::Papel;
                    if (PuntoEnCirculo(mousePos, btnTijera->posicion, btnTijera->tamanoSprite)) elegida = Jugada::Tijera;

                    if (elegida != Jugada::Ninguna) {
                        jugadaJugador = elegida;
                        jugadaCPU = ElegirJugadaCPU();
                        timer = 0.0f;
                        estado = EstadoJuego::ConteoRegresivo;
                    }
                }
                break;
            }

            case EstadoJuego::ConteoRegresivo: {
                timer += deltaTime;
                manoJugador->rotacion = std::sin(timer * 24.0f) * 0.25f;
                manoCPU->rotacion = -std::sin(timer * 24.0f) * 0.25f;

                if (timer >= 1.1f) {
                    manoJugador->rotacion = 0.0f;
                    manoCPU->rotacion = 0.0f;
                    timer = 0.0f;

                    int res = EvaluarRonda(jugadaJugador, jugadaCPU);
                    if (!hayAtacante) {
                        if (res == 1) { hayAtacante = true; jugadorEsAtacante = true; }
                        if (res == 2) { hayAtacante = true; jugadorEsAtacante = false; }
                        estado = EstadoJuego::MostrandoManos;
                    } else {
                        if (res == 0) {
                            ganoJugador = jugadorEsAtacante;
                            estado = EstadoJuego::FinPartida;
                        } else {
                            jugadorEsAtacante = (res == 1);
                            estado = EstadoJuego::MostrandoManos;
                        }
                    }
                }
                break;
            }

            case EstadoJuego::MostrandoManos: {
                timer += deltaTime;
                if (timer >= 1.4f) {
                    jugadaJugador = Jugada::Ninguna;
                    jugadaCPU = Jugada::Ninguna;
                    estado = EstadoJuego::EsperandoInput;
                }
                break;
            }

            case EstadoJuego::FinPartida: {
                if (clickNuevo) {
                    ReiniciarPartida();
                }
                break;
            }
        }

        if (hayAtacante) {
            indicadorAtacante->posicion.x = jugadorEsAtacante ? manoJugador->posicion.x : manoCPU->posicion.x;
        }

        Midas::Scene::OnUpdate(deltaTime);
    }

    void OnRender() override {
        if (estado == EstadoJuego::FinPartida) {
            if (ganoJugador) Midas::Renderer2D::Clear(0.10f, 0.30f, 0.18f, 1.0f);
            else             Midas::Renderer2D::Clear(0.32f, 0.10f, 0.12f, 1.0f);
        } else {
            Midas::Renderer2D::Clear(0.12f, 0.13f, 0.18f, 1.0f);
        }

        Midas::Renderer2D::BeginScene(camera);

        Jugada visualJugador = (estado == EstadoJuego::ConteoRegresivo) ? Jugada::Ninguna : jugadaJugador;
        Jugada visualCPU     = (estado == EstadoJuego::ConteoRegresivo) ? Jugada::Ninguna : jugadaCPU;

        Midas::Renderer2D::DrawQuad(manoJugador->posicion, manoJugador->tamanoSprite, ColorDeJugada(visualJugador), manoJugador->rotacion);
        Midas::Renderer2D::DrawQuad(manoCPU->posicion, manoCPU->tamanoSprite, ColorDeJugada(visualCPU), manoCPU->rotacion);

        if (hayAtacante) {
            Midas::Renderer2D::DrawQuad(indicadorAtacante->posicion, indicadorAtacante->tamanoSprite, { 1.0f, 0.85f, 0.1f, 1.0f });
        }

        if (estado == EstadoJuego::EsperandoInput) {
            Midas::Renderer2D::DrawQuad(btnPiedra->posicion, btnPiedra->tamanoSprite, *texRojo,     { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f);
            Midas::Renderer2D::DrawQuad(btnPapel->posicion,  btnPapel->tamanoSprite,  *texAzul,     { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f);
            Midas::Renderer2D::DrawQuad(btnTijera->posicion, btnTijera->tamanoSprite, *texAmarillo, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f);
        }

        entityManager.Render();
    }

    void OnUnload() override {
        delete texRojo;
        delete texAzul;
        delete texAmarillo;
        texRojo = nullptr;
        texAzul = nullptr;
        texAmarillo = nullptr;
    }
};
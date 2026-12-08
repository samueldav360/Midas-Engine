#include "Midas.h"
#include "JuegoMukJjiPpa.h"
#include "inicio.h"
#include <cstdlib>
#include <ctime>
#include <memory>

#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <unistd.h>
#include <libgen.h>
#endif

class AppMukJjiPpa : public Midas::Application {
private:
    std::unique_ptr<Midas::Scene> escenaActual;
    std::unique_ptr<Midas::Scene> escenaSiguiente;

public:
    AppMukJjiPpa() : Midas::Application(800, 600, "Mi Juego en Midas") {}

    void IrAMenu() {
        escenaSiguiente = std::make_unique<EscenaMenu>([this]() { IrAJuego(); });
    }

    void IrAJuego() {
        escenaSiguiente = std::make_unique<JuegoMukJjiPpa>([this]() { IrAMenu(); });
    }

    void OnStart() override {
        escenaActual = std::make_unique<EscenaMenu>([this]() { IrAJuego(); });
        escenaActual->OnLoad();
    }

    void OnUpdate(float deltaTime) override {
        if (escenaActual) {
            escenaActual->OnUpdate(deltaTime);
            escenaActual->OnRender();
        }

        if (escenaSiguiente) {
            escenaActual->OnUnload();
            escenaActual = std::move(escenaSiguiente);
            escenaActual->OnLoad();
        }
    }
};

int main() {
#ifdef __APPLE__
    char path[1024];
    uint32_t size = sizeof(path);
    if (_NSGetExecutablePath(path, &size) == 0) {
        chdir(dirname(path));
    }
#endif

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    AppMukJjiPpa app;
    app.Run();
    return 0;
}

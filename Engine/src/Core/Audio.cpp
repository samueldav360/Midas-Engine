#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "Core/Audio.h"
#include <iostream>

namespace Midas {
    static ma_engine s_AudioEngine;
    static bool s_Initialized = false;

    void Audio::Init() {
        if (ma_engine_init(nullptr, &s_AudioEngine) != MA_SUCCESS) {
            std::cerr << "Error al iniciar el motor de audio\n";
            return;
        }
        s_Initialized = true;
    }

    void Audio::Shutdown() {
        if (s_Initialized) {
            ma_engine_uninit(&s_AudioEngine);
            s_Initialized = false;
        }
    }

    void Audio::PlaySound(const std::string& path) {
        if (s_Initialized) {
            ma_engine_play_sound(&s_AudioEngine, path.c_str(), nullptr);
        }
    }
}
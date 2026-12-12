#pragma once
#include <string>

namespace Midas {
    class Audio {
    public:
        static void Init();
        static void Shutdown();
        static void PlaySound(const std::string& path);
    };
}
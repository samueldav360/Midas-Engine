#pragma once
#include "Core/Math.h"

namespace Midas {
    enum class Key {
        Space = 32,
        Enter = 257,
        Tab = 258,
        Backspace = 259,
        lShift = 340,
        rShift = 344,
        lCtrl = 341,
        rCtrl = 345,
        lalt = 342,
        ralt = 346,
        Escape = 256,
        Right = 262,
        Left = 263,
        Down = 264,
        Up = 265,
        A = 65,
        B = 66,
        C = 67,
        D = 68,
        E = 69,
        F = 70,
        G = 71,
        H = 72,
        I = 73,
        J = 74,
        K = 75,
        L = 76,
        M = 77,
        N = 78,
        O = 79,
        P = 80,
        Q = 81,
        R = 82,
        S = 83,
        T = 84,
        U = 85,
        V = 86,
        W = 87,
        X = 88,
        Y = 89,
        Z = 90,
        D0 = 48,
        D1 = 49,
        D2 = 50,
        D3 = 51,
        D4 = 52,
        D5 = 53,
        D6 = 54,
        D7 = 55,
        D8 = 56,
        D9 = 57

    };

    class Input {
    public:
        static bool IsKeyPressed(Key key);
        static bool IsMouseButtonPressed(int button);
        static vec2 GetMousePosition();
        static float GetMouseX();
        static float GetMouseY();
    };
}


#pragma once
#include <string>
#include <random>

const std::string elecciones[3] = {
    "piedra",
    "papel",
    "tijera"
};

const std::string tipos[8] = {
    "Bufon", "Terco", "Paranoico", "Observadora",
    "Imitador", "Farolera", "Calculador", "Camaleon"
};

struct Rival {
    std::string tipo = "Bufon";
    int vida = 300;
    std::string eleccion = "";
};

inline masRepetido(std::vector<std::string> historial)
    largo = historial.size();
    for 

inline int random(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

inline std::string elegirTipo() {
    return tipos[random(0, 7)];
}

inline std::string elegirBufon() {
    return elecciones[random(0, 2)];
}

inline std::string elegirTerco() {
    std::string fav = elecciones[elegidoTerco];
    std::string op2 = elecciones[(elegidoTerco + 1) % 3];
    std::string op3 = elecciones[(elegidoTerco + 2) % 3];

    int prob = random(1, 10);
    if (prob <= 6) {
        Rival.eleccion = fav
    }
    else if (prob <= 8) {
        Rival.eleccion = op2
    }
    else {
        Rival.eleccion = op3
    }
}

inline void elegirParanoico() {
    eleccionActual = Rival.eleccion
    elegirTerco() 
    while (Rival.eleccion == eleccionActual) {
        elegirTerco()
    }
}

inline void elegirObservadora() { 
    
}

inline void elegirImitador() {

}

inline void elegirFarolera() {

}

inline void elegirCalculador() {
    Rival.eleccion
}

inline void elegirCamaleon() { 

}

inline std::string predecirJugada() {
    int actual = 0
    if (jugador.eleccion == "papel") ultima = 1;
    else if (jugador.eleccion == "tijera") ultima = 2;
    int pred = 0;
    if (jugador.movimientos[1][ultima] > jugador.movimientos[pred][ultima]) pred = 1;
    if (jugador.movimientos[2][ultima] > jugador.movimientos[pred][ultima]) pred = 2;

    if (jugador.movimientos[pred][ultima] == 0) {
        std::string opciones[3] = {"piedra", "papel", "tijera"};
        return opciones[rand() % 3];
    }
    if (pred == 0) return "papel";
    if (pred == 1) return "tijera";
    return "piedra";
}
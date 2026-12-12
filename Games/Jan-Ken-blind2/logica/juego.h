#pragma once
#include <string>
#include <vector>
#include "Midas.h"
#include "rivales.h"

struct Jugador {
    int vida;
    std::string eleccion;
    std::string rol;
    std::vector<std::string> historial;
    int numPiedras = 0;
    int numTijeras = 0;
    int numPapeles = 0;
    int movimientos [3][3]={}
};




inline Jugador j1 = {100, "", "", {}};
inline Rival r1 = {elegirTipo(), 300, ""};

inline bool revisarGanador() {
    if (j1.vida <= 0) {
        return "rival"
    }
    else if(r1.vida <=0) {
        return "jugador"
    }
}

inline void jugadorAtacante() {
    if (j1.eleccion == r1.eleccion) {
        r1.vida -= 20;
    } 
    else
    {
        rondaInicial()
    }
}

inline void rivalAtacante() {
        if (j1.eleccion == r1.eleccion) {
        j1.vida -= 20;
    } 
    else {
        rondaInicial();
    }
}

inline void rondaInicial() {
    if (
        (j1.eleccion == "piedra" && r1.eleccion == "tijera") ||
        (j1.eleccion == "papel" && r1.eleccion == "piedra") ||
        (j1.eleccion == "tijera" && r1.eleccion == "papel"))
    {
        j1.rol = "atacante";
    }
    else {
        j1.rol = "defensa";
    }
}

inline void iniciarPartida() {
    int elegidoTerco = random(0, 2);
    while (j1.vida>0 && r1.vida) {
        
        if (j1.rol == "") {
            rondaInicial();
        }
        eleccionAnterior = Jugador.eleccion
        else if (j1.rol=="atacante"){
            jugadorAtacante();
        }
        else {
            rivalAtacante();
        }
        Jugador.historial.push_back(Jugador.eleccion)
        if (Jugador.eleccion == "piedra"){
            numPiedras += 1
            if (eleccionAnterior =="piedra"){
                Jugador.movimientos [0][0]+=1
            }
            else if (eleccionAnterior =="papel"){
                Jugador.movimientos [0][1]+=1
            }
            else if (eleccionAnterior =="tijera"){
                Jugador.movimientos [0][2]+=1
            }
        }

        else if (Jugador.eleccion == "papel"){
            numPapeles += 1
            if (eleccionAnterior =="piedra"){
                Jugador.movimientos [1][0]+=1
            }
            else if (eleccionAnterior =="papel"){
                Jugador.movimientos [1][1]+=1
            }
            else if (eleccionAnterior =="tijera"){
                Jugador.movimientos [1][2]+=1
            }
        }
        else if (Jugador.eleccion == "tijera"){
            numTijeras += 1
            if (eleccionAnterior =="piedra"){
                Jugador.movimientos [2][0]+=1
            }
            else if (eleccionAnterior =="papel"){
                Jugador.movimientos [2][1]+=1
            }
            else if (eleccionAnterior =="tijera"){
                Jugador.movimientos [2][2]+=1
            }
        }
        

    }
}

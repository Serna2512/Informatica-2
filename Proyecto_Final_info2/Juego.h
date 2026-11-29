#ifndef JUEGO_H
#define JUEGO_H

#include <memory>
#include "Nivel.h"

using namespace std;

class NivelConduccion;

class Juego
{
private:
    // Juego es dueño del nivel actual
    unique_ptr<Nivel> nivelActual;

public:
    Juego();
    ~Juego();

    void iniciarNivelConduccion();

    Nivel* getNivelActual() const;
    NivelConduccion* getNivelConduccion() const;
};

#endif
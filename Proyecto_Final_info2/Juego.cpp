#include "Juego.h"
#include "NivelConduccion.h"

Juego::Juego()
{
    nivelActual = nullptr;
}

Juego::~Juego()
{
}

void Juego::iniciarNivelConduccion()
{

    // Finalizar el nivel anterior si existe
    if (nivelActual != nullptr) {
        nivelActual->finalizar();
    }
    // Crear el nivel de conducción
    nivelActual = unique_ptr<Nivel>(new NivelConduccion());

    // Iniciar el nivel
    nivelActual->iniciar();
}

Nivel* Juego::getNivelActual() const
{
    return nivelActual.get();
}

NivelConduccion* Juego::getNivelConduccion() const
{
    return dynamic_cast<NivelConduccion*>(nivelActual.get()); //obtener punteri tipo NivelConduccion partiendo de puntero
    // tipo Nivel*
}
/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 26 abril 2026
 * @description Declaración de la clase BusquedaAleatoria,
 *              para genera otra solución aleatoria a partir de una solución dada, con el objetivo de realizar el shaking en el algoritmo GVNS.
 */
#pragma once
#include "Instancia.h"
#include "Solucion.h"

/**
 * @class BusquedaAleatoria
 * @brief  Clase abstracta que representa una búsqueda aleatoria.
 */
class BusquedaAleatoria {
  public:
    BusquedaAleatoria(const Instancia& instancia) : instancia_(instancia) {};
    virtual bool agitar(Solucion& solucionAlProblema, int k) = 0;
    ~BusquedaAleatoria() {};
  protected:
    const Instancia& instancia_;
};
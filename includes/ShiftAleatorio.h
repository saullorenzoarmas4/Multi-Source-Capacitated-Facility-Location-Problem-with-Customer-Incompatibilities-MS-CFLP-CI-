/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase ShiftAleatorio, que implementa la búsqueda aleatoria shift.
 */

#pragma once
#include "BusquedaAleatoria.h"

/**
 * @class ShiftAleatorio
 * @brief  Clase concreta que hereda de BusquedaAleatoria, y que implementa la búsqueda aleatoria shift.
 */
class ShiftAleatorio : public BusquedaAleatoria {
  public:
    ShiftAleatorio(const Instancia& instancia) : BusquedaAleatoria(instancia) {};
    bool agitar(Solucion& solucionAlProblema, int k) override;
    ~ShiftAleatorio() {};
};



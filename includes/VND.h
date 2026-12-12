/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase VND, que implementa la estrategia VND para mejorar una solución dada.
 */

#pragma once
#include "Mejoras.h"

/**
  * @class VND
  * @brief  Clase concreta que hereda de Mejoras, y que implementa la estrategia de mejora VND para mejorar una solución dada.
 */
class VND: public Mejoras {
  public:
    VND(const Instancia& instancia): Mejoras(instancia) {};
    void mejorarSolucion(Solucion& solucionAlProblema) override;
    ~VND() {};
};
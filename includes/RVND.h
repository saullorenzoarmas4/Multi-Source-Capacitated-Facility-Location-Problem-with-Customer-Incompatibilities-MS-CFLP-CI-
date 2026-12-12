/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
  * @description Declaración de la clase RVND, que implementa la búsqueda local RVND para mejorar una solución dada.
 */

 #pragma once
#include "Mejoras.h"

/**
 * @class RVND
 * @brief  Clase concreta que hereda de Mejoras, y que implementa la búsqueda local RVND para mejorar una solución dada.
 */
class RVND: public Mejoras {
  public:
    RVND(const Instancia& instancia): Mejoras(instancia) {};
    void  mejorarSolucion(Solucion& solucionAlProblema) override;
    ~RVND() {};
};
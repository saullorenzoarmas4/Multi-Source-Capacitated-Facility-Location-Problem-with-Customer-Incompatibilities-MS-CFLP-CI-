/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 26 abril 2026
 * @description Clase abstracta que define la interfaz para los diversos algoritmos a implementar.
 */
#pragma once
#include <memory>
#include "Instancia.h"
#include "Solucion.h"

/**
 * @class Algoritmo
 * @brief Clase abstracta que define la interfaz para los diversos algoritmos a implementar.
 * 
 */
class Algoritmo {
  public:
    virtual Solucion solve(const Instancia& instancia) = 0;
    virtual ~Algoritmo() {};
};
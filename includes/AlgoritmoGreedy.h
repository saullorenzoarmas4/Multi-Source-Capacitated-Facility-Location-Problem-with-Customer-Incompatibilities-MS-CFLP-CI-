/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase AlgoritmoGreedy, 
 *              que implementa un algoritmo voraz para resolver el problema de localización de almacenes.
 */
#pragma once
#include "Algoritmo.h"


/**
 * @class AlgoritmoGreedy
 * @brief  Clase concreta que hereda de Algoritmo, y que implementa un algoritmo greedy para resolver el problema.
 * 
 */
class AlgoritmoGreedy : public Algoritmo {
  public:
    Solucion solve(const Instancia& instancia) override;
    ~AlgoritmoGreedy() {};
};
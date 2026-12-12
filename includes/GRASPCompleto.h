/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase GRASPCompleto,
 *              que implementa el algoritmo GRASP para resolver el problema de localización de almacenes.
 */

#pragma once
#include <memory>
#include <algorithm>
#include <vector>
#include "Algoritmo.h"
#include "Mejoras.h"

/**
 * @class GRASPCompleto
 * @brief  Clase que implementa el algoritmo GRASP para resolver el problema de localización de almacenes.
 */
class GRASPCompleto : public Algoritmo {
  public:
    GRASPCompleto(const Instancia& instancia, std::shared_ptr<Mejoras> mejoraEscogida, int k_lrc = 10);
    Solucion faseConstructiva(const Instancia& instancia);
    Solucion solve(const Instancia& instancia) override;
    ~GRASPCompleto() {};
  private:
    int k_lrc_;
    std::shared_ptr<Mejoras> mejoraEscogida;
};
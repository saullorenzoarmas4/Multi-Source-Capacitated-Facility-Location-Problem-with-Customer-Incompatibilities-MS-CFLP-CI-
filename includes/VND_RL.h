/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase VND_RL, 
 *              qque implementa la estrategia de mejora VND con aprendizaje por refuerzo para mejorar una solución dada.
 */

#pragma once
#include "Mejoras.h"
#include <algorithm>

/**
 * @class VND_RL
 * @brief  Clase concreta que hereda de Mejoras, y que implementa la estrategia de mejora VND con aprendizaje por refuerzo para mejorar una solución dada.
 */
class VND_RL: public Mejoras {
  public:
    VND_RL(const Instancia& instancia, double alpha = 0.2, double epsilon = 0.2);
    void mejorarSolucion(Solucion& solucionAlProblema) override;
    ~VND_RL() {};
  private:
    std::vector<double> tablaQ_;
    double alpha_;
    double epsilon_;
};
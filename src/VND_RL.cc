/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase VND_RL, que implementa la estrategia de mejora VND_RL para mejorar una solución dada.
 */

#include <cstdlib>  
#include <iostream>
#include "../includes/VND_RL.h"

/**
 * @brief Construct a new vnd rl::vnd rl object
 * 
 * @param instancia 
 */
VND_RL::VND_RL(const Instancia& instancia, double alpha, double epsilon): Mejoras(instancia) {
  alpha_ = alpha;
  epsilon_ = epsilon;
  tablaQ_.resize(busquedasLocales_.size(), 0.5);
}

/**
 * @brief Mejora la solución actual utilizando la estrategia VND_RL.
 * 
 * @param solucionActual 
 */
void VND_RL::mejorarSolucion(Solucion& solucionActual) {
  int iteracionesSinMejora = 0;
  int numeroMaximoDeIteraciones = 0;
  const int MAX_ITER_SIN_MEJORA = 100; 
  const int MAX_ITERACIONES = 1000;
  while (iteracionesSinMejora < MAX_ITER_SIN_MEJORA && numeroMaximoDeIteraciones < MAX_ITERACIONES) {
    int k = 0;
    double probabilidadAleatoria = (double)rand() / RAND_MAX;
    if (probabilidadAleatoria < epsilon_) {
      k = rand() % busquedasLocales_.size();
    } else {
      k = std::max_element(tablaQ_.begin(), tablaQ_.end()) - tablaQ_.begin(); // restamos pq max_element devuelve un iterador, y queremos el índice
    }
    double costeAnterior = solucionActual.funcionObjetivo();
    busquedasLocales_[k]->explorar(solucionActual);
    double costeNuevo = solucionActual.funcionObjetivo();
    double r = 0.0;
    if (costeNuevo < costeAnterior - 0.0001) {
      r = 1.0;
    }
    tablaQ_[k] = tablaQ_[k] + alpha_ * (r - tablaQ_[k]);
    if (r == 1.0) {
      iteracionesSinMejora = 0;
    } else {
      iteracionesSinMejora++;
    }
    numeroMaximoDeIteraciones++;
  }
}
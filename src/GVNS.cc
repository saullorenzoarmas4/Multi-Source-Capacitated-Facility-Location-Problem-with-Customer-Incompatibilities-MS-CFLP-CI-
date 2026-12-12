/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase GVNS, 
 *              que implementa el algoritmo GVNS para resolver el problema de localización de almacenes
 */

#include "../includes/GVNS.h"

/**
 * @brief Construct a new GVNS::GVNS object
 * 
 * @param instancia 
 * @param mejoraEscogida 
 * @param k_max 
 */
GVNS::GVNS(const Instancia& instancia, std::shared_ptr<Mejoras> mejoraEscogida, int k_max) : k_max_(k_max), mejoraEscogida_(mejoraEscogida) {
  busquedaAleatoria_ = std::make_shared<ShiftAleatorio>(instancia);
}

/**
 * @brief Resuelve el problema de localización de almacenes utilizando el algoritmo GVNS.
 * 
 * @param instancia 
 * @return Solucion 
 */
Solucion GVNS::solve(const Instancia& instancia) {
  GRASPCompleto grasp(instancia, mejoraEscogida_, k_max_);
  Solucion mejorSolucion = grasp.faseConstructiva(instancia);
  Solucion solucionVecina = mejorSolucion;
  int iteracionesSinMejora = 0;
  int numeroMaximoDeIteraciones = 0;
  const int MAX_ITER_SIN_MEJORA = 100;
  const int MAX_ITERACIONES = 1000; 
  int k_max = k_max_; 
  while (iteracionesSinMejora < MAX_ITER_SIN_MEJORA && numeroMaximoDeIteraciones < MAX_ITERACIONES) {
    int k = 1;
    bool mejoraEnEstaIteracion = false;
    while (k <= k_max) {
      solucionVecina = mejorSolucion;
      busquedaAleatoria_->agitar(solucionVecina, k); 
      mejoraEscogida_->mejorarSolucion(solucionVecina); 
      if (solucionVecina.funcionObjetivo() < mejorSolucion.funcionObjetivo()) {
        mejorSolucion = solucionVecina;
        k = 1;         
        mejoraEnEstaIteracion = true;
      } else {
        k++;          
      }
    }
    if (!mejoraEnEstaIteracion) {
      iteracionesSinMejora++;
    } else {
      iteracionesSinMejora = 0;
    }
    numeroMaximoDeIteraciones++;
  }
  return mejorSolucion;
}
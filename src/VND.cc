/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase VND, que implementa la estrategia VND para mejorar una solución dada.
 */

#include "../includes/VND.h"

/**
 * @brief Implementación de la fase de mejora del algoritmo GRASP, que aplica la estrategia VND para mejorar la solución inicial construida en la fase constructiva.
 * 
 * @param solucionInicial 
 */
void VND::mejorarSolucion(Solucion& solucionInicial) {
  size_t i = 0;
  while (i < busquedasLocales_.size()) {
    bool mejoraEncontrada = busquedasLocales_[i]->explorar(solucionInicial);
    if (mejoraEncontrada) {
      i = 0; 
    } else {
      i++; 
    }
  }
}
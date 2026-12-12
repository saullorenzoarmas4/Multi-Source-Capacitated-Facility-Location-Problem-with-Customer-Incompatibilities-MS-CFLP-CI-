#include "../includes/RVND.h"

/**
 * @brief Implementación de la fase de mejora del algoritmo GRASP, que aplica la estrategia RVND para mejorar la solución inicial construida en la fase constructiva.
 * 
 * @param solucionInicial 
 */
void RVND::mejorarSolucion(Solucion& solucionInicial) {
  std::vector<size_t> entornosDisponibles;
  for (size_t i = 0; i < busquedasLocales_.size(); i++) {
    entornosDisponibles.push_back(i);
  }
  while (!entornosDisponibles.empty()) {
    int randomPos = std::rand() % entornosDisponibles.size();
    int indiceEntorno = entornosDisponibles[randomPos];
    bool mejoraEncontrada = busquedasLocales_[indiceEntorno]->explorar(solucionInicial);
    if (mejoraEncontrada) {
      entornosDisponibles.clear();
      for (size_t i = 0; i < busquedasLocales_.size(); i++) {
        entornosDisponibles.push_back(i);
      }
    } else {
      entornosDisponibles.erase(entornosDisponibles.begin() + randomPos);
    }
  }
}


/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase Lista, que se encarga de almacenar las relaciones entre clientes e instalaciones,
 *              y de proporcionar métodos para agregar y eliminar elementos de la lista.
 */
#include <algorithm>
#include "../includes/Lista.h"

/**
 * @brief Elimina un elemento de la lista en la posicion dada, si el elemento se encuentra en esa posicion.
 * 
 * @param elemento 
 * @param posicion 
 */
void Lista::eliminarElemento(const int elemento, const int posicion) {
  std::vector<int>& listaEnPosicion = lista_[posicion];
  auto it = std::find(listaEnPosicion.begin(), listaEnPosicion.end(), elemento);
  if (it != listaEnPosicion.end()) {
    listaEnPosicion.erase(it);
  }
}

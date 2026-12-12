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

#pragma once
#include <vector>

/**
 * @class Lista
 * @brief  Clase que se encarga de almacenar las relaciones entre clientes e instalaciones,
 *         y de proporcionar métodos para agregar y eliminar elementos de la lista.
 */
class Lista {
  public:
    Lista(const Lista& other) : lista_(other.lista_) {}
    Lista(const int numeroElementos) { lista_.resize(numeroElementos); }
    const std::vector<int>& getElementos(const int posicion) const { return lista_[posicion]; }
    void agregarElemento(const int elemento, const int posicion) { lista_[posicion].push_back(elemento); };
    void eliminarElemento(const int elemento, const int posicion);
  private:
    std::vector<std::vector<int>> lista_;
};
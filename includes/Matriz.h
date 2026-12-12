/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de una clase genérica Matriz<T>.
 */

#pragma once

#include <iomanip>
#include <iostream>
#include <vector>

/**
  * @class Matriz
  * @brief  Clase genérica que representa una matriz de elementos de tipo T, y que proporciona métodos para acceder y modificar sus elementos.
 */
template <typename T>
class Matriz {
  public:
    Matriz(int filas, int columnas);
    Matriz(const std::vector<std::vector<T>>& matriz) : matriz_(matriz) {}
    int getNumeroFilas() const { return static_cast<int>(matriz_.size()); }
    int getNumeroColumnas() const { return matriz_.empty() ? 0 : static_cast<int>(matriz_[0].size()); }
    T getValor(int fila, int columna) const { return matriz_.at(fila).at(columna); }
    void setValor(int fila, int columna, const T& valor) { matriz_.at(fila).at(columna) = valor; }
  private:
    std::vector<std::vector<T>> matriz_;
};

/**
 * @brief Construct a new Matriz< T>:: Matriz object
 * 
 * @tparam T 
 * @param filas 
 * @param columnas 
 */
template <typename T>
Matriz<T>::Matriz(int filas, int columnas) { 
  matriz_.resize(filas);
  for(int i = 0; i < filas; ++i) {
    matriz_[i].resize(columnas, T{});
  }
}

/**
 * @brief  Sobrecarga del operador de salida para la clase Matriz, que permite imprimir la matriz de forma legible.
 * 
 * @tparam T 
 * @param os 
 * @param m 
 * @return std::ostream& 
 */
template <typename T>
std::ostream& operator<<(std::ostream& os, const Matriz<T>& m) {
  for (int i = 0; i < m.getNumeroFilas(); ++i) {
    os << "| ";
    for (int j = 0; j < m.getNumeroColumnas(); ++j) {
      os << std::setw(3) << m.getValor(i, j) << " ";
    }
    os << "|" << std::endl;
  }
  return os;
}
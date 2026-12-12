/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase SwapClientes, que implementa la búsqueda local swap entre clientes para mejorar una solución dada.
 */

#pragma once
#include "BusquedaLocal.h"

/**
  * @class SwapClientes
  * @brief  Clase concreta que hereda de BusquedaLocal, y que implementa la búsqueda local swap entre clientes para mejorar una solución dada.
 */
class SwapClientes : public BusquedaLocal {
  public:
    SwapClientes(const Instancia& instancia) : BusquedaLocal(instancia) {};
    bool explorar(Solucion& solucionAlProblema) override;
    ~SwapClientes() {};
};
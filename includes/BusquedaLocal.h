/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase BusquedaLocal,
 *              que implementa la búsqueda local para mejorar una solución dada.
 */

#pragma once
#include "Instancia.h"
#include "Solucion.h"

/**
 * @class BusquedaLocal
 * @brief  Clase abstracta que representa una búsqueda local, es decir, una estrategia para mejorar una solución dada.
 */
class BusquedaLocal {
  public:
    BusquedaLocal(const Instancia& instancia) : instancia_(instancia) {};
    virtual bool explorar(Solucion& solucionAlProblema )= 0;
    ~BusquedaLocal() {};
  protected:
    const Instancia& instancia_;
};
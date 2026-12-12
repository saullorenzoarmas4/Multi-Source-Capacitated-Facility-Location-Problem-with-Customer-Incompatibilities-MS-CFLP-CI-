/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase EliminarIncompativilidades.
 */

#pragma once
#include "BusquedaLocal.h"

/**
 * @class EliminarIncompativilidades
 * @brief  Clase concreta que hereda de BusquedaLocal, y que implementa la búsqueda local eliminar incompatibilidades para mejorar una solución dada.
 */
class EliminarIncompativilidades : public BusquedaLocal {
  public:
    EliminarIncompativilidades(const Instancia& instancia) : BusquedaLocal(instancia) {};
    bool explorar(Solucion& solucionAlProblema) override;
    ~EliminarIncompativilidades() {};
};
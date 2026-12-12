/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase Mejoras, 
 *              que se encarga de almacenar las diversas búsquedas locales a aplicar para mejorar una solución
 */

#pragma once 
#include <memory>
#include "Instancia.h"
#include "Solucion.h"
#include "BusquedaLocal.h"
#include "includesBusquedas.h"

/**
  * @class Mejoras
  * @brief  Clase que se encarga de almacenar las diversas búsquedas locales a aplicar para mejorar una solución dada.
  */
class Mejoras {
  public:
    Mejoras(const Instancia& instancia); 
    virtual void mejorarSolucion(Solucion& solucionActual) = 0;
    virtual ~Mejoras() {};
  protected: 
    std::vector<std::shared_ptr<BusquedaLocal>> busquedasLocales_;
};
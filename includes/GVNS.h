/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase GVNS, 
 *              que implementa el algoritmo GVNS para resolver el problema de localización de almacenes.
 */

#pragma once
#include <memory>
#include "Algoritmo.h"
#include "BusquedaLocal.h"
#include "includesBusquedas.h"
#include "BusquedaAleatoria.h"
#include "ShiftAleatorio.h"
#include "GRASPCompleto.h"
#include "Mejoras.h"

/**
 * @class GVNS
 * @brief  Clase que implementa el algoritmo GVNS para resolver el problema de localización de almacenes.
 */
class GVNS : public Algoritmo {
  public:
    GVNS(const Instancia& instancia, std::shared_ptr<Mejoras> mejoraEscogida, int k_max = 1);
    Solucion solve(const Instancia& instancia) override;
    ~GVNS() {};
  private: 
    int k_max_;
    std::shared_ptr<Mejoras> mejoraEscogida_;
    std::shared_ptr<BusquedaAleatoria> busquedaAleatoria_;
};  

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase Solucion, que representa una solución al problema de localización de almacenes,
 */
#pragma once
#include <vector>
#include <algorithm>
#include "Matriz.h"
#include "Lista.h"
#include "Instancia.h"

/**
  * @class Solucion
  * @brief  Clase que representa una solución al problema de localización de almacenes.
 */
class Solucion {
  public:
    Solucion(const Instancia& instancia);
    double funcionObjetivo() ;
    double recalcularFuncionObjetivoCompleta(); // Al trabajar con decimales en los deltas, se puede perder presicion.
    bool esFactible();
    double calcularDesviacion(double mejorValorConocido);
    // "Getters/setters"
    void abrirInstalacion(int idAlmacen);
    void cerrarInstalacion(int idAlmacen);
    void asignarFraccionCliente(int idCliente, int idAlmacen, double fraccionDeDemanda);
    void quitarFraccionCliente(int idCliente, int idAlmacen, double fraccionAQuitar);

    bool estaInstalacionAbierta(int idAlmacen) { return instalacionesAbiertas_[idAlmacen]; }
    const double getFraccionAsignadaAlCliente(int idCliente, int idAlmacen) const  { return fraccionDemandaAsignada_.getValor(idCliente, idAlmacen); }
    const double getCapacidadResidual(int idAlmacen) const  { return capacidadRestante_[idAlmacen]; }
    const std::vector<int> getClientesAtendidosPor(int idAlmacen) { return clientesPorInstalacion_.getElementos(idAlmacen); }
    const int getNumIncompatiblesEnInstalacion(int idCliente, int idAlmacen) const { return numIncompatiblesEnInstalacion_.getValor(idCliente, idAlmacen);} 

    const double getNumeroDeInstalacionesAbiertas() const { return std::count(instalacionesAbiertas_.begin(), instalacionesAbiertas_.end(), true); }
    const double getCosteFijoDeAperturaTotal() const { return costeFijoDeAperturaTotal_; }
    const double getCosteTransporteTotal() const { return costeTransporteTotal_; }

    Solucion operator=(const Solucion& otraSolucion); 
  private:
    const Instancia& instancia_;

    std::vector<bool> instalacionesAbiertas_;
    Matriz<double> fraccionDemandaAsignada_;
    Matriz<bool> esClienteAtendidoPor_;

    std::vector<double> capacidadRestante_;
    Lista clientesPorInstalacion_;
    Lista instalacionesDelCliente_;
    Matriz<int> numIncompatiblesEnInstalacion_;

    double costeFijoDeAperturaTotal_;
    double costeTransporteTotal_;
    double costeTotal_;
};
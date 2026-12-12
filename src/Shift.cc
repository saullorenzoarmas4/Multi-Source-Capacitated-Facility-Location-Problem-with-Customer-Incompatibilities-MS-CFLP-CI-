/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase Shift, que implementa la búsqueda local shift para mejorar una solución dada.
 */

#include "../includes/Shift.h"

/**
 * @brief  Aplica  el shift a la solución actual, es decir, busca un movimiento de tipo shift que mejore la función objetivo y lo aplica.
 *         Si encuentra una mejora, devuelve true, sino devuelve false.
 * 
 * @param solucionActual 
 * @return true 
 * @return false 
 */
bool Shift::explorar(Solucion& solucionActual) {
  for (int cliente = 0; cliente < instancia_.getNumeroDeClientes(); ++cliente) {
    for (int instalacion1 = 0; instalacion1 < instancia_.getNumeroDeInstalaciones(); ++instalacion1) {
      double fraccionDeDemandaCubiertaActualmente = solucionActual.getFraccionAsignadaAlCliente(cliente, instalacion1);
      if (fraccionDeDemandaCubiertaActualmente < 0.00001) {
        continue;
      }
      for (int instalacion2 = 0; instalacion2 < instancia_.getNumeroDeInstalaciones(); ++instalacion2) {
        if (instalacion1 == instalacion2) {
          continue; 
        }
        double costeTransporteViejo = instancia_.getCosteDeTransporte(cliente, instalacion1);
        double costeTransporteNuevo = instancia_.getCosteDeTransporte(cliente, instalacion2);
        double capacidadRestanteAlmacen2 = solucionActual.getCapacidadResidual(instalacion2);
        if (capacidadRestanteAlmacen2 < 0.00001) {
          continue;
        }
        if (solucionActual.getNumIncompatiblesEnInstalacion(cliente, instalacion2) > 0) {
          continue;
        }
        double demandaTotalCliente = instancia_.getDemandaDelCliente(cliente);
        double demandaFisicaEnA1 = fraccionDeDemandaCubiertaActualmente * demandaTotalCliente;
        double demandaMover = std::min(demandaFisicaEnA1, capacidadRestanteAlmacen2);
        double fraccionAMover = demandaMover / demandaTotalCliente;
        // calcular el delta 
        double deltaPosibleCostoFuturo = (costeTransporteNuevo - costeTransporteViejo) * demandaMover;
        bool seAbririaInstalacion = !solucionActual.estaInstalacionAbierta(instalacion2);
        if (seAbririaInstalacion) {
           deltaPosibleCostoFuturo += instancia_.getCosteDeApertura(instalacion2); 
        }
        bool seCerrariaInstalacion = (std::abs(solucionActual.getCapacidadResidual(instalacion1) + demandaMover - instancia_.getCapacidadDeLaInstalcacion(instalacion1)) < 0.00001);
        if (seCerrariaInstalacion) {
          deltaPosibleCostoFuturo -= instancia_.getCosteDeApertura(instalacion1); 
        }
        if (deltaPosibleCostoFuturo < -0.00001) {
          if (seAbririaInstalacion) {
             solucionActual.abrirInstalacion(instalacion2);
          }
          solucionActual.asignarFraccionCliente(cliente, instalacion2, fraccionAMover);
          solucionActual.quitarFraccionCliente(cliente, instalacion1, fraccionAMover);
          if (seCerrariaInstalacion) {
             solucionActual.cerrarInstalacion(instalacion1);
          }     
          return true; 
        }
      }
    }
  }
  return false;
}
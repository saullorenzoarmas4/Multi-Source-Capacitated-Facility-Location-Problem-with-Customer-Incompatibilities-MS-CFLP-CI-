/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase SwapInstalaciones, que implementa la búsqueda local swap entre instalaciones para mejorar una solución dada.
 */

#include "../includes/SwapInstalaciones.h"

/**
 * @brief  Structura que representa un movimiento de swap entre instalaciones.
 */
struct Movimiento {
  int cliente;
  int origen;
  int destino;
  double fraccion;
};

/**
 * @brief  Aplica el swap a la solución actual, es decir, busca un movimiento de tipo swap que mejore la función objetivo y lo aplica.
 * 
 * @param solucionActual 
 * @return true 
 * @return false 
 */
bool SwapInstalaciones::explorar(Solucion& solucionActual) {
  int numInstalaciones = instancia_.getNumeroDeInstalaciones();
  for (int almacenAbierto = 0; almacenAbierto < numInstalaciones; ++almacenAbierto) {
    if (!solucionActual.estaInstalacionAbierta(almacenAbierto)) {
      continue;
    }
    for (int almacenCerrado = 0; almacenCerrado < numInstalaciones; ++almacenCerrado) {
      if (solucionActual.estaInstalacionAbierta(almacenCerrado)) {
        continue;
      }
      // Calculo del Delta
      double costeAperturaAbierto = instancia_.getCosteDeApertura(almacenAbierto);
      double costeAperturaCerrado = instancia_.getCosteDeApertura(almacenCerrado);
      double deltaCosto = costeAperturaCerrado - costeAperturaAbierto;
      std::vector<double> capTemporal(numInstalaciones);
      for (int i = 0; i < numInstalaciones; ++i) {
         capTemporal[i] = solucionActual.getCapacidadResidual(i);
      }
      std::vector<Movimiento> movimientosFuturos;
      bool factible = true;
      std::vector<int> clientesAMover = solucionActual.getClientesAtendidosPor(almacenAbierto);
      for (int cliente : clientesAMover) {
        double fraccionActual = solucionActual.getFraccionAsignadaAlCliente(cliente, almacenAbierto);
        double demandaTotalCliente = instancia_.getDemandaDelCliente(cliente);
        double demandaFisica = fraccionActual * demandaTotalCliente;
        // Intentar toda la demanda al cerrado 
        double demandaPosibleCerrado = std::min(demandaFisica, capTemporal[almacenCerrado]);
        if (demandaPosibleCerrado > 0.00001) {
          double fraccionAMover = demandaPosibleCerrado / demandaTotalCliente;
          double costeNuevo = instancia_.getCosteDeTransporte(cliente, almacenCerrado);
          double costeViejo = instancia_.getCosteDeTransporte(cliente, almacenAbierto);
          deltaCosto += (costeNuevo - costeViejo) * demandaPosibleCerrado;
          capTemporal[almacenCerrado] -= demandaPosibleCerrado;
          demandaFisica -= demandaPosibleCerrado;
          movimientosFuturos.push_back({cliente, almacenAbierto, almacenCerrado, fraccionAMover});
        }
        // Si sobra demanda, intentar reubicarla en otros abiertos
        if (demandaFisica > 0.00001) {
          for (int instalacionAbiertaAComprobar = 0; instalacionAbiertaAComprobar < numInstalaciones; ++instalacionAbiertaAComprobar) {
             if (instalacionAbiertaAComprobar == almacenAbierto || instalacionAbiertaAComprobar == almacenCerrado || !solucionActual.estaInstalacionAbierta(instalacionAbiertaAComprobar)) {
              continue;
            }
            if (capTemporal[instalacionAbiertaAComprobar] < 0.00001) {
              continue;
            }
            if (solucionActual.getNumIncompatiblesEnInstalacion(cliente, instalacionAbiertaAComprobar) > 0) {
              continue;
            }
            double demandaPosibleOtro = std::min(demandaFisica, capTemporal[instalacionAbiertaAComprobar]);
            double fraccionAMover = demandaPosibleOtro / demandaTotalCliente;
            double costeNuevo = instancia_.getCosteDeTransporte(cliente, instalacionAbiertaAComprobar);
            double costeViejo = instancia_.getCosteDeTransporte(cliente, almacenAbierto);
            deltaCosto += (costeNuevo - costeViejo) * demandaPosibleOtro;
            capTemporal[instalacionAbiertaAComprobar] -= demandaPosibleOtro;
            demandaFisica -= demandaPosibleOtro;
            movimientosFuturos.push_back({cliente, almacenAbierto, instalacionAbiertaAComprobar, fraccionAMover});

            if (demandaFisica < 0.00001) {
              break; 
            } 
          }
        }
        // Si no se consige mover todo no es factible.
        if (demandaFisica > 0.00001) {
          factible = false;
          break; 
        }
      }
      // Si todo va bien se hace el cambio.
      if (factible && deltaCosto < -0.00001) {
        solucionActual.abrirInstalacion(almacenCerrado);
        for (const auto& mov : movimientosFuturos) {
          solucionActual.asignarFraccionCliente(mov.cliente, mov.destino, mov.fraccion);
          solucionActual.quitarFraccionCliente(mov.cliente, mov.origen, mov.fraccion);
        }
        solucionActual.cerrarInstalacion(almacenAbierto);        
        return true; 
      }
    }
  }
  return false; 
}

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description  Implementación de la clase SwapClientes, que implementa la búsqueda local swap entre clientes para mejorar una solución dada.
 */

#include "../includes/SwapClientes.h"

/**
 * @brief  Aplica el swap de clientes a la solución actual, 
 *         es decir, busca un movimiento de tipo swap entre clientes que mejore la función objetivo y lo aplica.
 *  
 * @param solucionActual 
 * @return true 
 * @return false 
 */
bool SwapClientes::explorar(Solucion& solucionActual) {
  int numeroDeClientes = instancia_.getNumeroDeClientes();
  int numeroDeAlmacenes = instancia_.getNumeroDeInstalaciones();
  for (int cliente1 = 0; cliente1 < numeroDeClientes; ++cliente1) {
    for (int cliente2 = 0; cliente2 < numeroDeClientes; ++cliente2) {
      if (cliente1 == cliente2) {
        continue;
      }
      for (int almacen1 = 0; almacen1 < numeroDeAlmacenes; ++almacen1) {
        double fraccionCliente1A1 = solucionActual.getFraccionAsignadaAlCliente(cliente1, almacen1);
        if (!solucionActual.estaInstalacionAbierta(almacen1) || fraccionCliente1A1 < 0.00001) {
          continue;
        }
        for (int almacen2 = 0; almacen2 < numeroDeAlmacenes; ++almacen2) {
          if (almacen1 == almacen2) {
            continue;
          }
          double fraccionCliente2A2 = solucionActual.getFraccionAsignadaAlCliente(cliente2, almacen2);
          if (!solucionActual.estaInstalacionAbierta(almacen2) || fraccionCliente2A2 < 0.00001) {
            continue;
          }
          double demandaCliente1A1 = fraccionCliente1A1 * instancia_.getDemandaDelCliente(cliente1);
          double demandeCliente2A2 = fraccionCliente2A2 * instancia_.getDemandaDelCliente(cliente2);
          double demandaAtrasladar = std::min(demandaCliente1A1, demandeCliente2A2);

          double costeCliente1A1 = demandaAtrasladar * instancia_.getCosteDeTransporte(cliente1, almacen1);
          double costeCliente2A2 = demandaAtrasladar * instancia_.getCosteDeTransporte(cliente2, almacen2);

          double costeCliente1A2 = demandaAtrasladar * instancia_.getCosteDeTransporte(cliente1, almacen2);
          double costeCliente2A1 = demandaAtrasladar * instancia_.getCosteDeTransporte(cliente2, almacen1);

          double costeNuevo = costeCliente1A2 + costeCliente2A1;
          double costeViejo = costeCliente1A1 + costeCliente2A2;
          double deltaCoste = costeNuevo - costeViejo;
          if (deltaCoste >= -0.00001) {
            continue;
          }
          // Intercmabiamos la misma cantidad.
          if (solucionActual.getNumIncompatiblesEnInstalacion(cliente1, almacen2) > 0 ||
              solucionActual.getNumIncompatiblesEnInstalacion(cliente2, almacen1) > 0) {
            continue;
          }
          double fraccionAMoverC1 = demandaAtrasladar / instancia_.getDemandaDelCliente(cliente1);
          double fraccionAMoverC2 = demandaAtrasladar / instancia_.getDemandaDelCliente(cliente2);
          solucionActual.quitarFraccionCliente(cliente1, almacen1, fraccionAMoverC1);
          solucionActual.quitarFraccionCliente(cliente2, almacen2, fraccionAMoverC2);
          solucionActual.asignarFraccionCliente(cliente2, almacen1, fraccionAMoverC2);
          solucionActual.asignarFraccionCliente(cliente1, almacen2, fraccionAMoverC1);     
          return true; 
        }
      }
    }
  }
  return false;
}
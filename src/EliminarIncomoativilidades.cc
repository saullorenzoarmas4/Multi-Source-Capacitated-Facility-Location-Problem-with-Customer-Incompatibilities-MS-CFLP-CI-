/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase EliminarIncompativilidades.
 */

#include "../includes/EliminarIncompativilidades.h"

/**
 * @brief  Estructura para almacenar información sobre un enemigo del mejor enemigo, 
 *        que se va a trasladar a un nuevo almacen para eliminar incompatibilidades.
 */
struct nuevoAlmacenEnemigoDelEnemigo{
  int enemigoDelMejorEnemigo;
  int almacenOriginal;
  double fraccionAtrasladar;
};

/**
 * @brief Aplica el movimiento de eliminar incompatibilidades a la solución actual, 
 *        es decir, busca un movimiento de tipo eliminar incompatibilidades que mejore la función objetivo y lo aplica.
 * 
 * @param solucionActual 
 * @return true 
 * @return false 
 */
bool EliminarIncompativilidades::explorar(Solucion& solucionActual) {
  for (int almacen1 = 0; almacen1 < instancia_.getNumeroDeInstalaciones(); ++almacen1) {
    int mejorEnemigo = -1;
    int numeroDeEnemigosMejorEnemigo = 0;
    for (int cliente = 0; cliente < instancia_.getNumeroDeClientes(); ++cliente) {
      if (solucionActual.getFraccionAsignadaAlCliente(cliente, almacen1) < 0.00001) {
        continue;
      }
      int numeroEnemigos = instancia_.clientesIncompatiblesCon(cliente).size();      
      if (numeroEnemigos > numeroDeEnemigosMejorEnemigo) {
        mejorEnemigo = cliente;
        numeroDeEnemigosMejorEnemigo = numeroEnemigos;
      }
    }
    if (mejorEnemigo == -1) { 
      continue; 
    }

    double fraccionEnemigo = solucionActual.getFraccionAsignadaAlCliente(mejorEnemigo, almacen1);
    double demandaTapon = fraccionEnemigo * instancia_.getDemandaDelCliente(mejorEnemigo);
    double costeUnitarioAntiguoTapon = instancia_.getCosteDeTransporte(mejorEnemigo, almacen1);
    int mejorAlmacen = -1;
    double deltaCosteMejorAlmacen = 999999999.0;
    for (int almacen2 = 0; almacen2 < instancia_.getNumeroDeInstalaciones(); ++almacen2) {
      if (!solucionActual.estaInstalacionAbierta(almacen2) || almacen2 == almacen1) {
        continue;
      }
      if (solucionActual.getCapacidadResidual(almacen2) < 0.00001 || solucionActual.getCapacidadResidual(almacen2) < demandaTapon) {
        continue;
      }
      if (solucionActual.getNumIncompatiblesEnInstalacion(mejorEnemigo, almacen2) > 0) {
        continue;
      }
      double costeUnitarioNuevoTapon = instancia_.getCosteDeTransporte(mejorEnemigo, almacen2);
      double deltaCoste = (costeUnitarioNuevoTapon - costeUnitarioAntiguoTapon) * demandaTapon;
      if (deltaCoste < deltaCosteMejorAlmacen) {
        mejorAlmacen = almacen2;
        deltaCosteMejorAlmacen = deltaCoste;
      }
    }
    if (mejorAlmacen == -1) { 
      continue;
    }
    
    double huecoVirtual = solucionActual.getCapacidadResidual(almacen1) + (fraccionEnemigo * instancia_.getDemandaDelCliente(mejorEnemigo));
    double ahorroTotalEnemigos = 0.0;
    std::vector<nuevoAlmacenEnemigoDelEnemigo> enemigosAtrasladar;
    for (int enemigoDelMejorEnemigo : instancia_.clientesIncompatiblesCon(mejorEnemigo)) {
      for (int almacenActual = 0; almacenActual < instancia_.getNumeroDeInstalaciones(); ++almacenActual) {
        double fraccionEnemigoEnAlmacenActual = solucionActual.getFraccionAsignadaAlCliente(enemigoDelMejorEnemigo, almacenActual);
        if (fraccionEnemigoEnAlmacenActual < 0.00001) {
          continue;
        }
        double costeUnitarioAntiguo = instancia_.getCosteDeTransporte(enemigoDelMejorEnemigo, almacenActual);
        double costeUnitarioNuevo = instancia_.getCosteDeTransporte(enemigoDelMejorEnemigo, almacen1);
        double deltaCoste = costeUnitarioNuevo - costeUnitarioAntiguo;
        if (deltaCoste > -0.00001) {
          continue;
        }
        if (huecoVirtual < 0.00001) {
          break; 
        }
        if (solucionActual.getNumIncompatiblesEnInstalacion(enemigoDelMejorEnemigo, almacen1) > 1) { // Pq todavia no se ha ido fisiamente el mejor
          continue;
        }
        // Que los enemigos a trasladar sean enemigos entre si.
        bool conflictoEnLista = false;
        for (const auto& yaAceptado : enemigosAtrasladar) {
          for (int enemigoDeEste : instancia_.clientesIncompatiblesCon(enemigoDelMejorEnemigo)) {
            if (enemigoDeEste == yaAceptado.enemigoDelMejorEnemigo) {
              conflictoEnLista = true;
              break;
            }
          }
          if (conflictoEnLista) {
            break;
          } 
        }
        if (conflictoEnLista) {
          continue; 
        }
        double demandaEnemigoDelMejorEnemigo = fraccionEnemigoEnAlmacenActual * instancia_.getDemandaDelCliente(enemigoDelMejorEnemigo);
        double demandaAtrasladar = std::min(demandaEnemigoDelMejorEnemigo, huecoVirtual);
        double fraccionAtrasladar = demandaAtrasladar / instancia_.getDemandaDelCliente(enemigoDelMejorEnemigo);

        enemigosAtrasladar.push_back({enemigoDelMejorEnemigo, almacenActual, fraccionAtrasladar});
        ahorroTotalEnemigos += (costeUnitarioNuevo - costeUnitarioAntiguo) * demandaAtrasladar;
        huecoVirtual -= demandaAtrasladar;
      }
    }

    double deltaFinal = deltaCosteMejorAlmacen + ahorroTotalEnemigos;
    if (deltaFinal < -0.00001) {
      solucionActual.quitarFraccionCliente(mejorEnemigo, almacen1, fraccionEnemigo);
      solucionActual.asignarFraccionCliente(mejorEnemigo, mejorAlmacen, fraccionEnemigo);
      for (const auto& enemigoAtrasladar : enemigosAtrasladar) {
        solucionActual.quitarFraccionCliente(enemigoAtrasladar.enemigoDelMejorEnemigo, enemigoAtrasladar.almacenOriginal, enemigoAtrasladar.fraccionAtrasladar);
        solucionActual.asignarFraccionCliente(enemigoAtrasladar.enemigoDelMejorEnemigo, almacen1, enemigoAtrasladar.fraccionAtrasladar);
      }
      return true;
    }
  }
  return false;
}

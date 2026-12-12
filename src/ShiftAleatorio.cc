/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase ShiftAleatorio, que implementa la búsqueda aleatoria shift.
 */

#include "../includes/ShiftAleatorio.h"

/**
 * @brief Implementación del método agitar de la clase ShiftAleatorio, que realiza un movimiento de tipo shift aleatorio en la solución dada, con el objetivo de realizar el shaking en el algoritmo GVNS.
 * 
 * @param solucionAlProblema 
 * @param k 
 * @return true 
 * @return false 
 */
bool ShiftAleatorio::agitar(Solucion& solucionAlProblema, int k) {
  int movimientosRealizados = 0;
  int intentosFallidos = 0;
  const int MAX_INTENTOS = k * 20; 
  while (movimientosRealizados < k && intentosFallidos < MAX_INTENTOS) {
    int cliente = rand() % instancia_.getNumeroDeClientes();
    int instalacion1 = rand() % instancia_.getNumeroDeInstalaciones();
    int instalacion2 = rand() % instancia_.getNumeroDeInstalaciones();
    while (instalacion2 == instalacion1) {
      instalacion2 = rand() % instancia_.getNumeroDeInstalaciones();
    }
    double fraccionDeDemandaCubiertaActualmente = solucionAlProblema.getFraccionAsignadaAlCliente(cliente, instalacion1);
    if (fraccionDeDemandaCubiertaActualmente < 0.00001) {
      intentosFallidos++;
      continue; 
    }
    double capacidadRestanteAlmacen2 = solucionAlProblema.getCapacidadResidual(instalacion2);
    if (capacidadRestanteAlmacen2 < 0.00001) {
      intentosFallidos++;
      continue; 
    }
    if (solucionAlProblema.getNumIncompatiblesEnInstalacion(cliente, instalacion2) > 0) {
      intentosFallidos++;
      continue; 
    }
    double demandaTotalCliente = instancia_.getDemandaDelCliente(cliente);
    double demandaFisicaEnA1 = fraccionDeDemandaCubiertaActualmente * demandaTotalCliente;
    double demandaMover = std::min(demandaFisicaEnA1, capacidadRestanteAlmacen2);
    double fraccionAMover = demandaMover / demandaTotalCliente;
    
    bool seAbririaInstalacion = !solucionAlProblema.estaInstalacionAbierta(instalacion2);
    bool seCerrariaInstalacion = (std::abs(solucionAlProblema.getCapacidadResidual(instalacion1) + demandaMover - instancia_.getCapacidadDeLaInstalcacion(instalacion1)) < 0.00001);

    if (seAbririaInstalacion) {
       solucionAlProblema.abrirInstalacion(instalacion2);
    }
    solucionAlProblema.asignarFraccionCliente(cliente, instalacion2, fraccionAMover);
    solucionAlProblema.quitarFraccionCliente(cliente, instalacion1, fraccionAMover);
    if (seCerrariaInstalacion) {
       solucionAlProblema.cerrarInstalacion(instalacion1);
    }    
    movimientosRealizados++;
  }
  return movimientosRealizados > 0;
}
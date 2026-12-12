/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase AlgoritmoGreedy, 
 *              que implementa un algoritmo voraz para resolver el problema de localización de almacenes.
 */

#include <algorithm>
#include "../includes/AlgoritmoGreedy.h"

/**
 * @brief Resuelve el problema de localización de almacenes utilizando un algoritmo voraz.
 * 
 * @param instancia 
 * @return Solucion 
 */
Solucion AlgoritmoGreedy::solve(const Instancia& instancia) {
  // Fase 1
  std::vector<int> instalacionesOrdenadas(instancia.getNumeroDeInstalaciones());
  for (size_t instalacion = 0; instalacion < instalacionesOrdenadas.size(); ++instalacion) {
      instalacionesOrdenadas[instalacion] = instalacion;
  }
  std::sort(instalacionesOrdenadas.begin(), instalacionesOrdenadas.end(), 
    [&instancia](int instalacionA, int instalacionB) {
      return instancia.getCosteDeApertura(instalacionA) < instancia.getCosteDeApertura(instalacionB);
  });
  double demandaTotal = 0;
  for (int cliente = 0; cliente < instancia.getNumeroDeClientes(); ++cliente) {
    demandaTotal += instancia.getDemandaDelCliente(cliente);
  }
  double capacidadAcumulada = 0;
  Solucion solucionAlProblema(instancia);
  int indiceUltimaAbierta = -1;
  for (size_t i = 0; i < instalacionesOrdenadas.size(); ++i) {
    int instalacionActual = instalacionesOrdenadas[i];
    if (capacidadAcumulada < demandaTotal) {
      solucionAlProblema.abrirInstalacion(instalacionActual);
      capacidadAcumulada += instancia.getCapacidadDeLaInstalcacion(instalacionActual);
      indiceUltimaAbierta = i; 
    } else {
      break;
    }
  } 
  for (size_t i = indiceUltimaAbierta + 1; i < instalacionesOrdenadas.size() && i <= size_t(indiceUltimaAbierta + 5); ++i) {
    solucionAlProblema.abrirInstalacion(instalacionesOrdenadas[i]);
  }
  // Fase 2
  std::vector<int> almacenesAbiertos;
  for (int j = 0; j < instancia.getNumeroDeInstalaciones(); ++j) {
    if (solucionAlProblema.estaInstalacionAbierta(j)) { 
      almacenesAbiertos.push_back(j);
    }
  }
  for (int cliente = 0; cliente < instancia.getNumeroDeClientes(); ++cliente) {
    std::vector<int> listaMenorCosteUnitarioCliente = almacenesAbiertos;
    std::sort(listaMenorCosteUnitarioCliente.begin(), listaMenorCosteUnitarioCliente.end(), 
      [&instancia, cliente](int instalacionA, int instalacionB) {
        return instancia.getCosteDeTransporte(cliente, instalacionA) < instancia.getCosteDeTransporte(cliente, instalacionB);
      }
    );
    int i = 0;
    double demandaCliente = instancia.getDemandaDelCliente(cliente);
    while (demandaCliente > 0.00001 && i < (int)listaMenorCosteUnitarioCliente.size()) { 
      int instalacionActual = listaMenorCosteUnitarioCliente[i];
      bool hayClienteIncompatible = false; 
      for (int clienteIncompatible : instancia.clientesIncompatiblesCon(cliente)) {
        if (solucionAlProblema.getFraccionAsignadaAlCliente(clienteIncompatible, instalacionActual) > 0.0) {
          hayClienteIncompatible = true; 
          break;
        } 
      }
      if (!hayClienteIncompatible) {
        double capacidadInstalacion = solucionAlProblema.getCapacidadResidual(instalacionActual);        
        double demandaPosibleDeCubrir = std::min(demandaCliente, capacidadInstalacion);
        double fraccionAasignar = demandaPosibleDeCubrir / instancia.getDemandaDelCliente(cliente);
        solucionAlProblema.asignarFraccionCliente(cliente, instalacionActual, fraccionAasignar); // Ya resta la capacidad
        demandaCliente -= demandaPosibleDeCubrir;
      }
      ++i;
    }
  }
  return solucionAlProblema;
}
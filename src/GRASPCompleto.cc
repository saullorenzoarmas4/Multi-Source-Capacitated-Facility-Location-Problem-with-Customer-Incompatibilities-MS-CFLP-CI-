/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase GRASPCompleto,
 *             que implementa el algoritmo GRASP para resolver el problema de localización de almacenes.
 */

#include "../includes/GRASPCompleto.h"


GRASPCompleto::GRASPCompleto(const Instancia& instancia, std::shared_ptr<Mejoras> mejoraEscogida, int k_lrc) : k_lrc_(k_lrc), mejoraEscogida(mejoraEscogida) {}
/**
 * @brief Implementación de la fase constructiva del algoritmo GRASP, 
 *        que construye una solución inicial para el problema de localización de almacenes.
 * @param instancia 
 * @return Solucion 
 */
Solucion GRASPCompleto::faseConstructiva(const Instancia& instancia) {
  std::srand(static_cast<unsigned int>(std::time(nullptr)));
  std::vector<int> popularidadInstalaciones(instancia.getNumeroDeInstalaciones(), 0);
  std::vector<std::pair<int, double>> parDeArrepentimiento;
  for (int cliente = 0; cliente < instancia.getNumeroDeClientes(); ++cliente) {
    double AlmacenMenorDistancia = 9999999.0; 
    double segundoAlmacenMenorDistancia = 9999999.0; 
    int idInstalacionFavorita = -1;    
    for (int almacen = 0; almacen < instancia.getNumeroDeInstalaciones(); ++almacen) {
      double distancia = instancia.getCosteDeTransporte(cliente, almacen);
      if (distancia < AlmacenMenorDistancia) {
        segundoAlmacenMenorDistancia = AlmacenMenorDistancia;
        AlmacenMenorDistancia = distancia;
        idInstalacionFavorita = almacen; 
      } else if (distancia < segundoAlmacenMenorDistancia) {
        segundoAlmacenMenorDistancia = distancia;
      }
    }
    if (idInstalacionFavorita != -1) {
      popularidadInstalaciones[idInstalacionFavorita]++; 
    }
    double sufrimiento = (segundoAlmacenMenorDistancia - AlmacenMenorDistancia) * instancia.getDemandaDelCliente(cliente);
    parDeArrepentimiento.push_back({cliente, sufrimiento});
  }
  std::sort(parDeArrepentimiento.begin(), parDeArrepentimiento.end(), 
    [](const std::pair<int, double>& clienteA, const std::pair<int, double>& clienteB) {
      return clienteA.second > clienteB.second; 
  });

  Solucion solucionAlProblema(instancia);
  double factorPopularidad = 0.8;
  for (std::pair<int, double> clienteActual : parDeArrepentimiento) {
    double demandaClienteActual = instancia.getDemandaDelCliente(clienteActual.first);
    while (demandaClienteActual > 0.00001) { 
      std::vector<std::pair<int, double>> candidatosLRC;
      for (int instalacion = 0; instalacion < instancia.getNumeroDeInstalaciones(); ++instalacion) {
        if (solucionAlProblema.getCapacidadResidual(instalacion) < 0.00001) {
          continue;
        }
        bool hayClienteIncompatible = false;
        if (solucionAlProblema.getCapacidadResidual(instalacion) < instancia.getCapacidadDeLaInstalcacion(instalacion)) {
          for (int clienteIncompatible : instancia.clientesIncompatiblesCon(clienteActual.first)) {
            if (solucionAlProblema.getFraccionAsignadaAlCliente(clienteIncompatible, instalacion) > 0.0) {
              hayClienteIncompatible = true;
              break;
            } 
          }
        }
        if (!hayClienteIncompatible) {
          double costeTransporte = instancia.getCosteDeTransporte(clienteActual.first, instalacion);
          double costeApertura = 0;
          if (!solucionAlProblema.estaInstalacionAbierta(instalacion)) {
            double capacidadTotal = instancia.getCapacidadDeLaInstalcacion(instalacion);
            double costeDeApertura = instancia.getCosteDeApertura(instalacion);
            double costeProporcionadoAlCliente = (costeDeApertura / capacidadTotal) * demandaClienteActual;
            double popularidadInstalacion = popularidadInstalaciones[instalacion];
            double rebajaPorPopularidad = popularidadInstalacion * factorPopularidad;
            rebajaPorPopularidad = std::min(0.80, rebajaPorPopularidad);
            costeApertura = costeProporcionadoAlCliente * (1 - rebajaPorPopularidad) ;
          }
          double valorObjetivo = costeTransporte + costeApertura; 
          candidatosLRC.push_back(std::pair<int,double>(instalacion,valorObjetivo)); 
        }
      }

      if (!candidatosLRC.empty()) {
        std::sort(candidatosLRC.begin(), candidatosLRC.end(), 
          [](const std::pair<int, double>& valorObjetivoA, const std::pair<int, double>& valorObjetivoB) {
            return valorObjetivoA.second < valorObjetivoB.second;
          }
        );

        int k = k_lrc_;
        int opcionesReales = std::min(k, (int)candidatosLRC.size());
        int indiceAleatorio = rand() % opcionesReales;
        int mejorAlmacen = candidatosLRC[indiceAleatorio].first;
        if (!solucionAlProblema.estaInstalacionAbierta(mejorAlmacen)) {
          solucionAlProblema.abrirInstalacion(mejorAlmacen);
        }
        double capacidadInstalacion = solucionAlProblema.getCapacidadResidual(mejorAlmacen);        
        double demandaPosibleDeCubrir = std::min(demandaClienteActual, capacidadInstalacion);
        double fraccionAasignar = demandaPosibleDeCubrir / instancia.getDemandaDelCliente(clienteActual.first);
        solucionAlProblema.asignarFraccionCliente(clienteActual.first, mejorAlmacen, fraccionAasignar); // Ya resta la capacidad
        demandaClienteActual -= demandaPosibleDeCubrir;
      } else {
        break;
      }
    }
  }
  return solucionAlProblema;
}



/**
 * @brief  Implementación del método solve de la clase GRASPCompleto,
 *        que ejecuta el algoritmo GRASP completo para resolver el problema de localización de almacenes.
 * @param instancia 
 * @return Solucion 
 */
Solucion GRASPCompleto::solve(const Instancia& instancia) {
  Solucion mejorSolucionGlobal(instancia);
  double mejorCosteGlobal = 999999999.0; 
  for (int i = 0; i < 500; ++i) {
    Solucion solucionInicial = faseConstructiva(instancia);
    mejoraEscogida->mejorarSolucion(solucionInicial);
    if (solucionInicial.funcionObjetivo() < mejorCosteGlobal) {
      mejorSolucionGlobal = solucionInicial;
      mejorCosteGlobal = solucionInicial.funcionObjetivo();
    }
  }
  return mejorSolucionGlobal;
}
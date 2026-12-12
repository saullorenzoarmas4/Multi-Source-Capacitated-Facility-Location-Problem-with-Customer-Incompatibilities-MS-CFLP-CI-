/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 26 abril 2026
 * @description Implementación del programa principal para ejecutar los algoritmos de resolución del problema de localización de almacenes.
 */

#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <fstream>
#include "./includes/Instancia.h"
#include "./includes/Solucion.h"
#include "./includes/Algoritmo.h"
#include "./includes/includesAlgoritmos.h"
#include "./includes/includesMejoras.h"

/**
 * @brief Función para ejecutar el algoritmo voraz y mostrar los resultados en una tabla formateada.
 * 
 * @param out 
 * @param nombreInstancia 
 * @param mejorValorConocido 
 * @param inst 
 */
void ejecutarGreedy(std::ostream& out, const std::string& nombreInstancia, const int mejorValorConocido, const Instancia& inst) {
  out << "\n=====================================================================================================================================\n";
  out << "                                                       ALGORITMO VORAZ (MS-CFLP-CI)                                                    \n";
  out << "=====================================================================================================================================\n";
  out << std::left 
      << std::setw(15) << "Instancia" 
      << std::setw(25) << "Instalaciones Abiertas" 
      << std::setw(15) << "Coste Fijo" 
      << std::setw(20) << "Coste Asignacion" 
      << std::setw(15) << "Coste Total" 
      << std::setw(15) << "¿Factible?" 
      << std::setw(15) << "Desviacion(%)"
      << std::setw(15) << "CPU_Time(ms)" << "\n";
  out << "--------------------------------------------------------------------------------------------------------------------------------------\n";
  
  AlgoritmoGreedy greedy;
  auto start = std::chrono::high_resolution_clock::now();
  Solucion sol = greedy.solve(inst);
  auto end = std::chrono::high_resolution_clock::now();
  auto tiempo = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

  std::string factibleStr = sol.esFactible() ? "Si" : "No";
  
  out << std::left 
      << std::setw(15) << nombreInstancia 
      << std::setw(25) << (int)sol.getNumeroDeInstalacionesAbiertas() 
      << std::setw(15) << sol.getCosteFijoDeAperturaTotal() 
      << std::setw(20) << sol.getCosteTransporteTotal() 
      << std::setw(15) << sol.funcionObjetivo() 
      << std::setw(15) << factibleStr 
      << std::setw(15) << std::fixed << std::setprecision(2) << sol.calcularDesviacion(mejorValorConocido)
      << std::setw(15) << tiempo << std::endl;
}

/**
 * @brief Función para ejecutar el algoritmo GRASP y mostrar los resultados en una tabla formateada.
 * 
 * @param out 
 * @param nombreInstancia 
 * @param mejorValorConocido 
 * @param inst 
 */
void ejecutarGRASP(std::ostream& out, const std::string& nombreInstancia, const int mejorValorConocido, const Instancia& inst, int numeroEjecuciones = 3) {
  out << "\n================================================================================================================================================\n";
  out << "                                                      ALGORITMO GRASP (Ajuste y Resultados)                                               \n";
  out << "================================================================================================================================================\n";
  out << std::left 
      << std::setw(15) << "Instancia" 
      << std::setw(6)  << "LRC" 
      << std::setw(8)  << "Ejec." 
      << std::setw(25) << "Instalaciones Abiertas" 
      << std::setw(15) << "Coste Fijo" 
      << std::setw(20) << "Coste Asignacion" 
      << std::setw(15) << "Coste Total" 
      << std::setw(15) << "¿Factible?" 
      << std::setw(15) << "Desviacion(%)"
      << std::setw(15) << "CPU_Time(ms)" << "\n";
  out << "-----------------------------------------------------------------------------------------------------------------------------------------------\n";
  
  std::vector<int> lrcs = {2, 3}; 
  for (int lrc : lrcs) {
    for (int ejec = 1; ejec <= numeroEjecuciones; ejec++) {
      auto mejora = std::make_shared<VND>(inst);
      GRASPCompleto grasp(inst, mejora, lrc); 

      auto start = std::chrono::high_resolution_clock::now();
      Solucion sol = grasp.solve(inst);
      auto end = std::chrono::high_resolution_clock::now();
      auto tiempo = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

      std::string factibleStr = sol.esFactible() ? "Si" : "No";
      
      out << std::left 
          << std::setw(15) << nombreInstancia 
          << std::setw(6)  << lrc 
          << std::setw(8)  << ejec 
          << std::setw(25) << (int)sol.getNumeroDeInstalacionesAbiertas() 
          << std::setw(15) << sol.getCosteFijoDeAperturaTotal() 
          << std::setw(20) << sol.getCosteTransporteTotal() 
          << std::setw(15) << sol.funcionObjetivo() 
          << std::setw(15) << factibleStr 
          << std::setw(15) << std::fixed << std::setprecision(2) << sol.calcularDesviacion(mejorValorConocido)
          << std::setw(15) << tiempo << std::endl;
    }
  }
}
  
/**
 * @brief Función para ejecutar el algoritmo GVNS y mostrar los resultados en una tabla formateada.
 * 
 * @param out 
 * @param nombreInstancia 
 * @param mejorValorConocido 
 * @param inst 
 */
void ejecutarGVNS(std::ostream& out, const std::string& nombreInstancia, const int mejorValorConocido, const Instancia& inst,
                  const std::vector<double>& alphas, const std::vector<double>& epsilons, int numeroEjecuciones = 3) {
  out << "\n=========================================================================================================================================================================\n";
  out << "                                                        ALGORITMO GVNS (Ajuste y Resultados)                                                                         \n";
  out << "=========================================================================================================================================================================\n";
  out << std::left 
      << std::setw(15) << "Instancia" 
      << std::setw(12) << "Alpha(Lda)"
      << std::setw(12) << "Epsilon"
      << std::setw(8)  << "Ejec." 
      << std::setw(25) << "Instalaciones Abiertas" 
      << std::setw(15) << "Coste Fijo" 
      << std::setw(20) << "Coste Asignacion" 
      << std::setw(15) << "Coste Total" 
      << std::setw(15) << "¿Factible?" 
      << std::setw(15) << "Desviacion(%)"
      << std::setw(15) << "CPU_Time(ms)" << "\n";
  out << "-------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n";
  
  const size_t numPares = std::min(alphas.size(), epsilons.size());
  for (size_t i = 0; i < numPares; ++i) {
    const double alpha = alphas[i];
    const double epsilon = epsilons[i];
    for (int ejec = 1; ejec <= numeroEjecuciones; ejec++) {
      auto mejoraRL = std::make_shared<VND_RL>(inst, alpha, epsilon);
      GVNS gvns(inst, mejoraRL);

      auto start = std::chrono::high_resolution_clock::now();
      Solucion sol = gvns.solve(inst);
      auto end = std::chrono::high_resolution_clock::now();
      auto tiempo = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

      std::string factibleStr = sol.esFactible() ? "Si" : "No";
      
      out << std::left 
          << std::setw(15) << nombreInstancia 
          << std::setw(12) << std::fixed << std::setprecision(2) << alpha
          << std::setw(12) << std::fixed << std::setprecision(2) << epsilon
          << std::setw(8)  << ejec 
          << std::setw(25) << (int)sol.getNumeroDeInstalacionesAbiertas() 
          << std::setw(15) << sol.getCosteFijoDeAperturaTotal() 
          << std::setw(20) << sol.getCosteTransporteTotal() 
          << std::setw(15) << sol.funcionObjetivo() 
          << std::setw(15) << factibleStr 
          << std::setw(15) << std::fixed << std::setprecision(2) << sol.calcularDesviacion(mejorValorConocido)
          << std::setw(15) << tiempo << std::endl;
    }
  }
}

/**
 * @brief Función para ejecutar una instancia manualmente y mostrar los resultados.
 */
void ejecutarInstanciaManual() {
  std::string nombreFichero;
  int mejorValorConocido = 0; 
  const std::vector<double> alphas = {0.10, 0.20};
  const std::vector<double> epsilons = {0.10, 0.20};
  
  std::cout << "\n--- MODO MANUAL ---\n";
  std::cout << "  Introduce el nombre del fichero (ej. wlp01.dzn): ";
  std::cin >> nombreFichero;
  std::cout << "  Introduce el valor de la mejor solucion conocida: ";
  std::cin >> mejorValorConocido;

  int opcionSalida = 0;
  std::cout << "\n  ¿Donde quieres ver los resultados?\n";
  std::cout << "  1. Mostrar por consola\n";
  std::cout << "  2. Guardar en un fichero (.txt)\n";
  std::cout << "  Elige una opcion (1 o 2): ";
  std::cin >> opcionSalida;
  try {
    Instancia inst("Public/" + nombreFichero);
    if (opcionSalida == 1) {
      std::cout << "\n\n*** PROCESANDO INSTANCIA: " << nombreFichero << " ***\n";
      ejecutarGreedy(std::cout, nombreFichero, mejorValorConocido, inst);
      ejecutarGRASP(std::cout, nombreFichero, mejorValorConocido, inst);
      ejecutarGVNS(std::cout, nombreFichero, mejorValorConocido, inst, alphas, epsilons);
    } 
    else if (opcionSalida == 2) {
      std::string nombreBase = nombreFichero.substr(0, nombreFichero.find('.'));
      std::string nombreArchivo = "salidas/resultado_" + nombreBase + ".txt";
      std::ofstream archivo(nombreArchivo);
      if (archivo.is_open()) {
        std::cout << "  Procesando y guardando en '" << nombreArchivo << "'... ";
        ejecutarGreedy(archivo, nombreFichero, mejorValorConocido, inst);
        ejecutarGRASP(archivo, nombreFichero, mejorValorConocido, inst);
        ejecutarGVNS(archivo, nombreFichero, mejorValorConocido, inst, alphas, epsilons);
        archivo.close();
        std::cout << "[OK]\n";
      } else {
        std::cerr << "  Error al abrir el archivo: " << nombreArchivo << "\n";
      }
    } else {
      std::cout << "  Opcion no valida. Volviendo al menu...\n";
    }
  } catch (const std::exception& e) {
    std::cerr << "  [ERROR] No se pudo procesar la instancia: " << e.what() << "\n";
  }
}

/**
 * @brief Función para ejecutar los experimentos y mostrar los resultados en una tabla formateada.
 */
void ejecutarExperimentos() {
  std::vector<std::pair<std::string, int>> instancias = {
    {"wlp01.dzn", 28716},
    {"wlp02.dzn", 52952},
    {"wlp03.dzn", 64296},
    {"wlp04.dzn", 84633}
  };
  const std::vector<double> alphas = {0.10, 0.20};
  const std::vector<double> epsilons = {0.10, 0.20};

  int opcion = 0;
  std::cout << "\n========================================\n";
  std::cout << " MENU DE EXPERIMENTOS MS-CFLP-CI\n";
  std::cout << "========================================\n";
  std::cout << " 1. Mostrar resultados por consola\n";
  std::cout << " 2. Guardar resultados en ficheros (.txt)\n";
  std::cout << " Elige una opcion (1 o 2): ";
  std::cin >> opcion;

  for (const auto& datos : instancias) {
    Instancia inst("Public/" + datos.first);
    if (opcion == 1) {
      std::cout << "\n\n*** PROCESANDO INSTANCIA: " << datos.first << " ***\n";
      ejecutarGreedy(std::cout, datos.first, datos.second, inst);
      ejecutarGRASP(std::cout, datos.first,  datos.second, inst);
      ejecutarGVNS(std::cout, datos.first,  datos.second, inst, alphas, epsilons);
    } else if (opcion == 2) {
      std::string nombreBase = datos.first.substr(0, datos.first.find('.'));
      std::string nombreArchivo = "salidas/resultado_" + nombreBase + ".txt";
      std::ofstream archivo(nombreArchivo);
      if (archivo.is_open()) {
        std::cout << "Procesando y guardando " << datos.first << " en '" << nombreArchivo << "'... ";
        ejecutarGreedy(archivo, datos.first, datos.second, inst);
        ejecutarGRASP(archivo, datos.first,  datos.second, inst);
        ejecutarGVNS(archivo, datos.first,  datos.second, inst, alphas, epsilons);
        archivo.close();
        std::cout << "[OK]\n";
      } else {
        std::cerr << "Error al abrir el archivo: " << nombreArchivo << "\n";
      }
    } else {
      std::cout << "Opcion no valida. Saliendo...\n";
      return;
    }
  }
}

/**
 * @brief Función para ejecutar una instancia específica una sola vez.
 * 
 */
void ejecutarInstanciaUnaVez() {
  std::string nombreFichero;
  int mejorValorConocido = 0;
  std::cout << "introduce el nombre del fichero (ej. wlp01.dzn): ";
  std::cin >> nombreFichero;
  std::cout << "introduce el valor de la mejor solucion conocida: ";
  std::cin >> mejorValorConocido;
  const double alpha = 0.10;
  const double epsilon = 0.10;

  try {
    Instancia inst("Public/" + nombreFichero);
    std::cout << "\n\n*** PROCESANDO INSTANCIA: " << nombreFichero << " ***\n";
    std::cout << "\n--- ALGORITMO VORAZ ---\n";
    ejecutarGreedy(std::cout, nombreFichero, mejorValorConocido, inst);
    std::cout << "\n--- ALGORITMO GRASP ---\n";
    ejecutarGRASP(std::cout, nombreFichero, mejorValorConocido, inst, 1);
    std::cout << "\n--- ALGORITMO GVNS ---\n";
    ejecutarGVNS(std::cout, nombreFichero, mejorValorConocido, inst, {alpha}, {epsilon}, 1);

  } catch (const std::exception& e) {
    std::cerr << "  [ERROR] No se pudo procesar la instancia: " << e.what() << "\n";
  }
}

/**
 * @brief Función para ejecutar el algoritmo voraz y la fase constructiva del GRASP sobre una instancia concreta.
 * 
 */
void ejecutarInstanciaGRASPConstructivaYVoraz() {
  std::string nombreFichero;
  int mejorValorConocido = 0;

  std::cout << "\n--- MODO GRASP CONSTRUCTIVA Y VORAZ ---\n";
  std::cout << "  Introduce el nombre del fichero (ej. wlp01.dzn): ";
  std::cin >> nombreFichero;
  std::cout << "  Introduce el valor de la mejor solucion conocida: ";
  std::cin >> mejorValorConocido;

  try {
    Instancia inst("Public/" + nombreFichero);

    std::cout << "\n\n*** PROCESANDO INSTANCIA: " << nombreFichero << " ***\n";
    ejecutarGreedy(std::cout, nombreFichero, mejorValorConocido, inst);

    std::cout << "\n================================================================================================================================================\n";
    std::cout << "                                                 ALGORITMO GRASP (FASE CONSTRUCTIVA)                                                \n";
    std::cout << "================================================================================================================================================\n";
    std::cout << std::left
              << std::setw(15) << "Instancia"
              << std::setw(6)  << "LRC"
              << std::setw(25) << "Instalaciones Abiertas"
              << std::setw(15) << "Coste Fijo"
              << std::setw(20) << "Coste Asignacion"
              << std::setw(15) << "Coste Total"
              << std::setw(15) << "¿Factible?"
              << std::setw(15) << "Desviacion(%)"
              << std::setw(15) << "CPU_Time(ms)" << "\n";
    std::cout << "-----------------------------------------------------------------------------------------------------------------------------------------------\n";

    auto mejora = std::make_shared<VND>(inst);
    const int lrc = 1;
    GRASPCompleto grasp(inst, mejora, lrc);

    auto start = std::chrono::high_resolution_clock::now();
    Solucion sol = grasp.faseConstructiva(inst);
    auto end = std::chrono::high_resolution_clock::now();
    auto tiempo = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::string factibleStr = sol.esFactible() ? "Si" : "No";

    std::cout << std::left
              << std::setw(15) << nombreFichero
              << std::setw(6)  << lrc
              << std::setw(25) << (int)sol.getNumeroDeInstalacionesAbiertas()
              << std::setw(15) << sol.getCosteFijoDeAperturaTotal()
              << std::setw(20) << sol.getCosteTransporteTotal()
              << std::setw(15) << sol.funcionObjetivo()
              << std::setw(15) << factibleStr
              << std::setw(15) << std::fixed << std::setprecision(2) << sol.calcularDesviacion(mejorValorConocido)
              << std::setw(15) << tiempo << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "  [ERROR] No se pudo procesar la instancia: " << e.what() << "\n";
  }
}

/**
 * @brief Muestra el menú principal y permite al usuario seleccionar una opción.
 */
void mostrarMenuPrincipal() {
  int opcion = 0;
  do {
    std::cout << "\n========================================================\n";
    std::cout << "   MS-CFLP-CI: OPTIMIZACION DE LOCALIZACION (P5)\n";
    std::cout << "========================================================\n";
    std::cout << "  1. Ejecutar bateria de pruebas completa (Analisis)\n";
    std::cout << "  2. Ejecutar una instancia manual\n";
    std::cout << "  3. Ejecutar una instancia una sola vez\n";
    std::cout << "  4. Ejecutar una instancia con GRASP constructiva y voraz\n";
    std::cout << "  5. Salir\n";
    std::cout << "  Elige una opcion: ";
    
    if (!(std::cin >> opcion)) { 
      std::cin.clear();
      std::cin.ignore(10000, '\n');
      opcion = 0;
    }

    switch (opcion) {
      case 1:
        ejecutarExperimentos();
        break;
      case 2:
        ejecutarInstanciaManual();
        break;
      case 3:
        ejecutarInstanciaUnaVez();
        break;
      case 4:
        ejecutarInstanciaGRASPConstructivaYVoraz();
        break;
      case 5:
        std::cout << "  Saliendo del programa. ¡Hasta pronto!\n";
        break;
      default:
        std::cout << "  [!] Opcion no valida. Intenta de nuevo.\n";
    }
  } while (opcion != 5);
}

/**
 * @brief Función principal del programa, que inicia el menú principal y maneja excepciones críticas.
 * 
 * @return int 
 */
int main() {
  try {
    mostrarMenuPrincipal();
  } catch (const std::exception& e) {
    std::cerr << "\n[ERROR CRITICO EN MAIN]: " << e.what() << std::endl;
    return 1;
  }
  return 0;
}
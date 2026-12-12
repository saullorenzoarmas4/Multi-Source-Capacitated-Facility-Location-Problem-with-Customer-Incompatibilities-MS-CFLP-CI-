/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase Mejoras, 
 *              que se encarga de almacenar las diversas búsquedas locales a aplicar para mejorar una solución dada.
 */

#include "../includes/Mejoras.h"

/**
 * @brief Construct a new Mejoras:: Mejoras object
 * 
 * @param instancia 
 */
Mejoras::Mejoras(const Instancia& instancia) {
  busquedasLocales_.push_back(std::make_shared<Shift>(instancia));
  busquedasLocales_.push_back(std::make_shared<SwapInstalaciones>(instancia));
  busquedasLocales_.push_back(std::make_shared<SwapClientes>(instancia));
  busquedasLocales_.push_back(std::make_shared<EliminarIncompativilidades>(instancia));
}
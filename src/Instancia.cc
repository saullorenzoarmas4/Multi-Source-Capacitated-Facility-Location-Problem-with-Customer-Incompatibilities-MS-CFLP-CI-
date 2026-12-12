/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase Instancia, 
 *              que se encarga de leer la información de una instancia del problema 
 *              desde un fichero de texto y almacenarla en sus atributos.
 */

#include <iostream>
#include <algorithm>
#include <exception>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include "../includes/Instancia.h"

/**
 * @brief Construct a new Instancia:: Instancia object
 * 
 * @param ficheroEntrada 
 */
Instancia::Instancia(const std::string& ficheroEntrada): costesUnitariosTransporte_(0,0) {
  instalaciones_ = 0;
  clientes_ = 0;
  capacidadesMaximasInstaciones_.resize(0);
  costesFijosDeApertura_.resize(0);
  demandaDeLosClientes_.resize(0);
  numeroDeClientesIncompatiles_ = 0;
  paresClientesIncompatibles_.resize(0);
  leerFicheroEntrada(ficheroEntrada);
}

/**
 * @brief  Asigna los numeros leidos a las variables correspondientes de la clase
 * 
 * @param numerosLeidos 
 */
void Instancia::asignarNumeros(const std::vector<std::pair<std::string, int>>& numerosLeidos) {
  for (const std::pair<std::string, int>& numeroActual : numerosLeidos) {
    if (numeroActual.first == "Warehouses") {
      this->instalaciones_ = numeroActual.second;
    } else if(numeroActual.first == "Stores") {
      this->clientes_ = numeroActual.second;
    } else {
      this->numeroDeClientesIncompatiles_ = numeroActual.second;
    }
  }
}

/**
 * @brief Asigna los vectores leidos a las variables correspondientes de la clase
 * 
 * @param vectoresLeidos 
 */
void Instancia::asignarVectores(const std::vector<std::pair<std::string, std::vector<int>>>& vectoresLeidos) {
  for (const std::pair<std::string, std::vector<int>>& vectorActual : vectoresLeidos) {
    if (vectorActual.first == "Capacity") {
      this->capacidadesMaximasInstaciones_ = vectorActual.second;
    } else if(vectorActual.first == "FixedCost") {
      this->costesFijosDeApertura_ = vectorActual.second;
    } else {
      this->demandaDeLosClientes_ = vectorActual.second;
    }
  }
}

/**
 * @brief  Recibe una linea que contiene el nombre de la variable y su valor, y devuelve un par con el nombre de la variable y su valor convertido a int
 * 
 * @param linea 
 * @return std::pair<std::string, int> 
 */
std::pair<std::string, int> Instancia::leerNumeros(const std::string &linea) {
  std::stringstream delineaAFlujo(linea);  //Ignora espacios
  std::string nombreNumero;
  char igual;
  int valorNumero;
  delineaAFlujo >> nombreNumero >> igual >> valorNumero;
  return std::pair<std::string, int>(nombreNumero, valorNumero);
}

/**
 * @brief Recibe una linea que contiene el nombre del vector y su valor, y devuelve un par con el nombre del vector y su valor convertido a vector de int
 * 
 * @param linea 
 * @return std::pair<std::string, std::vector<int>> 
 */
std::pair<std::string, std::vector<int>> Instancia::leerVectores(const std::string &linea) {
  int posicionIgual = linea.find("=");
  std::string nombreVector = linea.substr(0, posicionIgual - 1);

  std::string vectorEnString = linea.substr(posicionIgual + 2);
  int inicioVector = vectorEnString.find("[");
  int finVector = vectorEnString.find("]");
  int cantidadDeNumeros = finVector - inicioVector - 1;
  std::string soloNumeros = vectorEnString.substr(inicioVector + 1, cantidadDeNumeros);  // "num1, num2, ..""

  std::replace(soloNumeros.begin(), soloNumeros.end(), ',', ' '); // num1 num2 ...

  std::stringstream flujoDeNumeros(soloNumeros);
  std::string numeroAmeter;
  std::vector<int> valorVector;
  while (flujoDeNumeros >> numeroAmeter) { 
    valorVector.push_back(std::stoi(numeroAmeter)); 
  }
  return std::pair<std::string, std::vector<int>>(nombreVector, valorVector);
}

/**
 * @brief Recibe una linea que contiene los pares de clientes incompatibles, y devuelve un vector con los pares de clientes incompatibles.
 * 
 * @param linea 
 * @return std::vector<std::pair<int, int>> 
 */
std::vector<std::pair<int, int>> Instancia::leerPares(const std::string &linea) {
  int posicionIgual = linea.find("=");
  std::string parEnString = linea.substr(posicionIgual + 2);
  int inicioVector = parEnString.find("[");
  int finVector = parEnString.find("]");

  int cantidadDePares = finVector - inicioVector - 1;
  std::string soloPares = parEnString.substr(inicioVector + 1, cantidadDePares);  // "| cliente1,cliente2 | cliente3,cliente4 | ..""

  std::replace(soloPares.begin(), soloPares.end(), '|', ' '); // " cliente1,cliente2   cliente3,cliente4   .."
  std::stringstream flujoDePares(soloPares);
  int cliente1;
  char coma;
  int cliente2;

  std::vector<std::pair<int, int>> paresIncompatibles;
  while (flujoDePares >> cliente1 >> coma >> cliente2) {
    paresIncompatibles.push_back(std::make_pair(cliente1 - 1, cliente2 - 1)); // pq los clientes empiezan en 1 y c++ en 0
  }
  return paresIncompatibles;
}

/**
 * @brief  Recibe un vector de lineas que contienen los costes unitarios de transporte, y devuelve una matriz con los costes unitarios de transporte.
 * 
 * @param lineas 
 * @return Matriz<int> 
 */
Matriz<int> Instancia::leerMatrices(const std::vector<std::string> &lineas) {
  Matriz<int> costesTrasporte(this->clientes_, this->instalaciones_);
  int filaActual = 0;
  int columnaActual = 0;
  for (size_t z = 0; z < lineas.size(); z++) {
    std::string lineaLimpia = lineas[z];
    if (z == 0) {
      lineaLimpia = lineaLimpia.substr(lineaLimpia.find("=") + 2);
    }

    std::replace(lineaLimpia.begin(), lineaLimpia.end(), '[', ' ');
    std::replace(lineaLimpia.begin(), lineaLimpia.end(), ']', ' ');
    std::replace(lineaLimpia.begin(), lineaLimpia.end(), '|', ' ');
    std::replace(lineaLimpia.begin(), lineaLimpia.end(), ',', ' ');
    std::replace(lineaLimpia.begin(), lineaLimpia.end(), ';', ' ');

    std::stringstream deLineaAflujo(lineaLimpia);
    std::string numeroAmeter;

    while (deLineaAflujo >> numeroAmeter) {
      costesTrasporte.setValor(filaActual, columnaActual, std::stoi(numeroAmeter));
      columnaActual++;
      if (columnaActual == costesTrasporte.getNumeroColumnas()) {
        columnaActual = 0;
        filaActual++;
      }
    }
  }
  return costesTrasporte;
}

/**
 * @brief  Recibe el nombre del fichero de entrada, lee el fichero y asigna los valores leidos a los atributos correspondientes de la clase.
 * 
 * @param ficheroEntrada 
 */
void Instancia::leerFicheroEntrada(const std::string& ficheroEntrada) {
  std::ifstream archivoEntrada(ficheroEntrada);
  if (!archivoEntrada.is_open()) {
    throw std::runtime_error("El archivo de entrada no se pudo abrir");
  }
  std::string linea = "";
  std::vector<std::pair<std::string, int>> numerosLeidos;
  std::vector<std::pair<std::string, std::vector<int>>> vectoresLeidos;
  bool esMatriz = false;
  std::vector<std::string> lineasMatriz;
  while(std::getline(archivoEntrada, linea)) {
    auto punteroBasura = std::remove(linea.begin(), linea.end(), '\r'); // Amontona la basura al final de la linea
    linea.erase(punteroBasura, linea.end());
    if (esMatriz) {
      lineasMatriz.push_back(linea);
      if (linea.find("]") != std::string::npos) {
        esMatriz = false;
      }
    } else {
      if (linea.find("Capacity") != std::string::npos || linea.find("FixedCost") != std::string::npos || linea.find("Goods") != std::string::npos) {
        vectoresLeidos.push_back(leerVectores(linea));
      } else if (linea.find("IncompatiblePairs") != std::string::npos) {
        this->paresClientesIncompatibles_ = leerPares(linea);
      } else if (linea.find("Warehouses") != std::string::npos || linea.find("Stores") != std::string::npos || linea.find("Incompatibilities") != std::string::npos) {
        numerosLeidos.push_back(leerNumeros(linea));
      } else if (linea.find("SupplyCost") != std::string::npos) {
        esMatriz = true;
        lineasMatriz.push_back(linea);
        if (linea.find("]") != std::string::npos) { //Por si la matriz esta en una sola linea
          esMatriz = false;
        }
      } else if (linea.empty()) {
        continue;
      } else {
        throw std::runtime_error("Entrada invalida");
      }
    }
  }
  asignarNumeros(numerosLeidos);
  asignarVectores(vectoresLeidos);
  this->costesUnitariosTransporte_ = leerMatrices(lineasMatriz);
}

/**
 * @brief  Imprime por consola la información de la instancia.
 */
void Instancia::imprimirInstancia() {
  std::cout << "Numero de instalaciones: " << this->instalaciones_ << std::endl;
  std::cout << "Numero de clientes: " << this->clientes_ << std::endl;
  std::cout << "Capacidades maximas de las instalaciones: ";
  for (int capacidad : this->capacidadesMaximasInstaciones_) {
    std::cout << capacidad << " ";
  }
  std::cout << std::endl;
  std::cout << "Costes fijos de apertura: ";
  for (int coste : this->costesFijosDeApertura_) {
    std::cout << coste << " ";
  }
  std::cout << std::endl;
  std::cout << "Demanda de los clientes: ";
  for (int demanda : this->demandaDeLosClientes_) {
    std::cout << demanda << " ";
  }
  std::cout << std::endl;
  std::cout << "Costes unitarios de transporte: " << std::endl;
  std::cout << costesUnitariosTransporte_ << std::endl;
  std::cout << "Pares de clientes incompatibles: ";
  for (const std::pair<int, int>& par : this->paresClientesIncompatibles_) {
    std::cout << "(" << par.first + 1 << ", " << par.second + 1 << ") "; // sumo 1 para mostrar los clientes empezando en 1
  }

  std::cout << "numero de clientes incompatiles: " << this->numeroDeClientesIncompatiles_ << std::endl;
  std::cout << "---------------------------------------------" << std::endl;
  std::cout << "numero de clientes incompatiles segun el numero de pares incompatibles: " << this->paresClientesIncompatibles_.size() << std::endl;
  std::cout << "---------------------------------------------" << std::endl;
  std::cout << "Dimensiones de la matriz de costes unitarios de transporte: " << costesUnitariosTransporte_.getNumeroFilas() << " x " << costesUnitariosTransporte_.getNumeroColumnas() << std::endl;
}

/**
 * @brief  Devuelve un vector con los clientes incompatibles con el cliente dado, 
 *         buscando en el vector de pares de clientes incompatibles.
 * 
 * @param idCliente 
 * @return std::vector<int> 
 */
std::vector<int> Instancia::clientesIncompatiblesCon(const int idCliente) const {
  std::vector<int> clientesIncompatibles;
  for(const std::pair<int,int>& parActual : this->paresClientesIncompatibles_) {
    if (parActual.first == idCliente) {
      clientesIncompatibles.push_back(parActual.second);
    } else if (parActual.second == idCliente) {
      clientesIncompatibles.push_back(parActual.first);
    }
  }
  return clientesIncompatibles;
}
/**
 * @brief  Operador de asignación para la clase Instancia.
 * 
 * @param otraInstancia 
 * @return Instancia 
 */
Instancia Instancia::operator=(const Instancia& otraInstancia) {
  if (this != &otraInstancia) {
    this->instalaciones_ = otraInstancia.instalaciones_;
    this->clientes_ = otraInstancia.clientes_;
    this->capacidadesMaximasInstaciones_ = otraInstancia.capacidadesMaximasInstaciones_;
    this->costesFijosDeApertura_ = otraInstancia.costesFijosDeApertura_;
    this->demandaDeLosClientes_ = otraInstancia.demandaDeLosClientes_;
    this->costesUnitariosTransporte_ = otraInstancia.costesUnitariosTransporte_;
    this->numeroDeClientesIncompatiles_ = otraInstancia.numeroDeClientesIncompatiles_;
    this->paresClientesIncompatibles_ = otraInstancia.paresClientesIncompatibles_;
  }
  return *this;
}
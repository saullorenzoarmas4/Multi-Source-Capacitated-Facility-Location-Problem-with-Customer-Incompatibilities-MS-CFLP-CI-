/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Declaración de la clase Instancia, 
 *              que se encarga de leer la información de una instancia del problema 
 *              desde un fichero de texto y almacenarla en sus atributos.
 */

#pragma once
#include <vector>
#include "matriz.h"

/**
 * @class Instancia
 * @brief  Clase que se encarga de leer la información de una instancia del problema 
 *         desde un fichero de texto y almacenarla en sus atributos.
 */
class Instancia {
  public:
    Instancia(const std::string& ficheroEntrada);
    const int getNumeroDeInstalaciones() const { return this->instalaciones_; }
    const int getNumeroDeClientes() const { return this->clientes_; }
    const int getCapacidadDeLaInstalcacion(const int idAlmacen) const { return this->capacidadesMaximasInstaciones_[idAlmacen]; }
    const int getCosteDeApertura(const int idAlmacen) const { return this->costesFijosDeApertura_[idAlmacen]; }
    const int getDemandaDelCliente(const int idCliente) const  { return this->demandaDeLosClientes_[idCliente]; }
    const int getCosteDeTransporte(const int idCliente, const int idAlmacen) const { return this->costesUnitariosTransporte_.getValor(idCliente, idAlmacen); }
    std::vector<int> clientesIncompatiblesCon(const int idCliente) const ;
    void imprimirInstancia();
    Instancia operator=(const Instancia& otraInstancia);
  private:  
    int instalaciones_;
    int clientes_;
    std::vector<int> capacidadesMaximasInstaciones_;
    std::vector<int> costesFijosDeApertura_;
    std::vector<int> demandaDeLosClientes_;
    Matriz<int> costesUnitariosTransporte_;
    int numeroDeClientesIncompatiles_;
    std::vector<std::pair<int,int>> paresClientesIncompatibles_;

    void leerFicheroEntrada(const std::string& ficheroEntrada);
    std::pair<std::string, int> leerNumeros(const std::string& linea);
    std::pair<std::string, std::vector<int>> leerVectores(const std::string& linea);
    Matriz<int> leerMatrices(const std::vector<std::string>& lineas);
    std::vector<std::pair<int,int>> leerPares(const std::string& linea);
    void asignarNumeros(const std::vector<std::pair<std::string, int>>& numerosLeidos);
    void asignarVectores(const std::vector<std::pair<std::string, std::vector<int>>>& vectoresLeidos);
};
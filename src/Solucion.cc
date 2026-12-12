/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 * @author Saúl Lorenzo Armas
 * @since 3 abril 2026
 * @description Implementación de la clase Solucion, que representa una solución al problema de localización de almacenes,
 */

#include "../includes/Solucion.h"

/**
 * @brief Construct a new Solucion:: Solucion object
 * 
 */
Solucion::Solucion(const Instancia& instancia) : instancia_(instancia), fraccionDemandaAsignada_(0,0), esClienteAtendidoPor_(0,0), clientesPorInstalacion_(0), instalacionesDelCliente_(0), numIncompatiblesEnInstalacion_(0,0) {
  const int numeroDeInstalaciones = instancia_.getNumeroDeInstalaciones();
  const int numeroDeClientes = instancia_.getNumeroDeClientes();
  this->instalacionesAbiertas_.resize(numeroDeInstalaciones, false);
  this->fraccionDemandaAsignada_ = Matriz<double>(numeroDeClientes, numeroDeInstalaciones);
  this->esClienteAtendidoPor_ = Matriz<bool>(numeroDeClientes, numeroDeInstalaciones);
  this->capacidadRestante_.resize(numeroDeInstalaciones);
  for (size_t i = 0; i < capacidadRestante_.size(); ++i) {
    capacidadRestante_[i] = double(instancia.getCapacidadDeLaInstalcacion(i));
  }
  this->clientesPorInstalacion_ = Lista(numeroDeInstalaciones);
  this->instalacionesDelCliente_ = Lista(numeroDeClientes);
  this->numIncompatiblesEnInstalacion_ = Matriz<int>(numeroDeClientes, numeroDeInstalaciones);
  this-> costeFijoDeAperturaTotal_ = 0.0;
  this->costeTransporteTotal_ = 0.0;
  this-> costeTotal_ = 0.0;
}


/**
 * @brief Calcula el valor de la función objetivo para la solución actual haciendo uso de los deltas.
 * 
 * @return double 
 */
double Solucion::funcionObjetivo() {
  this->costeTotal_ = this->costeFijoDeAperturaTotal_ + this->costeTransporteTotal_;
  return costeTotal_;
}

/**
 * @brief  Mira cuanto se desvia la solucion obtenida del mejor valor conocido, y devuelve ese valor en porcentaje.
 * 
 * @param mejorValorConocido 
 * @return double 
 */
double Solucion::calcularDesviacion(const double mejorValorConocido) {
  return (((this->costeTotal_ - mejorValorConocido) / mejorValorConocido) * 100);
}

/**
 * @brief Abre una instalación, actualizando el coste fijo de apertura total.
 * 
 * @param idAlmacen 
 */
void Solucion::abrirInstalacion(int idAlmacen) {
  if (!this->instalacionesAbiertas_[idAlmacen]) {
    this->instalacionesAbiertas_[idAlmacen] = true;
    this->costeFijoDeAperturaTotal_ += this->instancia_.getCosteDeApertura(idAlmacen);
  }
}

/**
 * @brief Cierra una instalación, actualizando el coste fijo de apertura total.
 * 
 * @param idAlmacen 
 */
void Solucion::cerrarInstalacion(int idAlmacen) {
  if (this->instalacionesAbiertas_[idAlmacen]) {
    this->instalacionesAbiertas_[idAlmacen] = false;
    this->costeFijoDeAperturaTotal_ -= this->instancia_.getCosteDeApertura(idAlmacen);
  }
}

/**
 * @brief  Asigna parte o toda la demanda de un cliente a una instalación, actualizando el coste de transporte total y las estructuras de datos auxiliares.
 * 
 * @param idCliente 
 * @param idAlmacen 
 * @param fraccionDeDemandaResuelta 
 */
void Solucion::asignarFraccionCliente(int idCliente, int idAlmacen, double fraccionDeDemandaResuelta) {
  double fraccionAnterior = this->fraccionDemandaAsignada_.getValor(idCliente, idAlmacen);
  if (fraccionAnterior == 0.0) {
    this->esClienteAtendidoPor_.setValor(idCliente, idAlmacen, true);
    this->clientesPorInstalacion_.agregarElemento(idCliente, idAlmacen);
    this->instalacionesDelCliente_.agregarElemento(idAlmacen, idCliente);
    for (const int clienteIncompatibleActual: this->instancia_.clientesIncompatiblesCon(idCliente)) {
      int valorActualDeClientesIncompatibles = this->numIncompatiblesEnInstalacion_.getValor(clienteIncompatibleActual, idAlmacen);
      this->numIncompatiblesEnInstalacion_.setValor(clienteIncompatibleActual, idAlmacen, ++valorActualDeClientesIncompatibles);
    }
  }
  this->fraccionDemandaAsignada_.setValor(idCliente,idAlmacen,fraccionDeDemandaResuelta + fraccionAnterior);
  double cantidadDeDemandaAllevar = this->instancia_.getDemandaDelCliente(idCliente) * fraccionDeDemandaResuelta;
  this->capacidadRestante_[idAlmacen] -= cantidadDeDemandaAllevar;
  double costeUnitario = this->instancia_.getCosteDeTransporte(idCliente, idAlmacen);
  costeTransporteTotal_ += (costeUnitario * cantidadDeDemandaAllevar);
}

/**
 * @brief  Quita una fracción de la demanda asignada a un cliente de una instalación, actualizando el coste de transporte total y las estructuras de datos auxiliares.
 * 
 * @param idCliente 
 * @param idAlmacen 
 * @param fraccionAQuitar 
 */
void Solucion::quitarFraccionCliente(int idCliente, int idAlmacen, double fraccionAQuitar) {
  double fraccionAnterior = this->fraccionDemandaAsignada_.getValor(idCliente, idAlmacen);
  if (fraccionAnterior == 0.0 || fraccionAQuitar == 0.0) {
    return;
  }
  double fraccionDeDemandaAdejar = fraccionAnterior - fraccionAQuitar;
  if (fraccionDeDemandaAdejar < 0.0001) { //Por si numeros negativos
    fraccionDeDemandaAdejar = 0.0;
  }
  this->fraccionDemandaAsignada_.setValor(idCliente,idAlmacen,fraccionDeDemandaAdejar);
  if (fraccionDeDemandaAdejar == 0.0) {
    this->esClienteAtendidoPor_.setValor(idCliente, idAlmacen, false);
    this->clientesPorInstalacion_.eliminarElemento(idCliente, idAlmacen);
    this->instalacionesDelCliente_.eliminarElemento(idAlmacen, idCliente);
    for (const int clienteIncompatibleActual: this->instancia_.clientesIncompatiblesCon(idCliente)) {
      int valorActualDeClientesIncompatibles = this->numIncompatiblesEnInstalacion_.getValor(clienteIncompatibleActual, idAlmacen);
      this->numIncompatiblesEnInstalacion_.setValor(clienteIncompatibleActual, idAlmacen, --valorActualDeClientesIncompatibles);
    }
  }
  double cantidadDeDemandaAQuitar = this->instancia_.getDemandaDelCliente(idCliente) * fraccionAQuitar;
  this->capacidadRestante_[idAlmacen] += cantidadDeDemandaAQuitar;
  double costeUnitario = instancia_.getCosteDeTransporte(idCliente, idAlmacen);
  costeTransporteTotal_ -= (costeUnitario * cantidadDeDemandaAQuitar);
}

/**
 * @brief Comprueba si la solución es factible, es decir, si se cumplen todas las restricciones del problema.
 * 
 * @return true 
 * @return false 
 */
bool Solucion::esFactible() {
  bool esFactible = true;
  for (int cliente  = 0; cliente < this->fraccionDemandaAsignada_.getNumeroFilas(); ++cliente) {
    double demandaCubierta = 0.0;
    for (int instalacion  = 0; instalacion < this->fraccionDemandaAsignada_.getNumeroColumnas(); ++instalacion) {
      demandaCubierta += this->fraccionDemandaAsignada_.getValor(cliente,instalacion);
    }
    if (std::abs(demandaCubierta - 1.0) > 0.0001) {
      esFactible = false;
      return esFactible;
    }
  }
  for (int instalacion = 0; instalacion < this->fraccionDemandaAsignada_.getNumeroColumnas(); ++instalacion) {
    double capacidadTotalCalculada = 0.0;
    double capacidadInstalacion = this->instancia_.getCapacidadDeLaInstalcacion(instalacion);
    for(int cliente  = 0; cliente < this->fraccionDemandaAsignada_.getNumeroFilas(); ++cliente) {
      double fraccionUsada = this->fraccionDemandaAsignada_.getValor(cliente,instalacion);
      if (fraccionUsada > 0.0) {
        if (!instalacionesAbiertas_[instalacion]) {
          esFactible = false;
          return esFactible;
        }
        double demandaCliente = this->instancia_.getDemandaDelCliente(cliente);
        capacidadTotalCalculada += fraccionUsada * demandaCliente;
        for (int clienteIncompatible : this->instancia_.clientesIncompatiblesCon(cliente)) {
          if (this->fraccionDemandaAsignada_.getValor(clienteIncompatible, instalacion) > 0.0) {
            esFactible = false;
            return esFactible; 
          }
        }
      }
    }
    if (capacidadTotalCalculada > capacidadInstalacion + 0.0001) {
      esFactible = false;
      return esFactible;
    }
  }
  return esFactible;
}

/**
 * @brief Recalcula el valor de la función objetivo para la solución actual haciendo un cálculo completo desde cero, sin hacer uso de los deltas.
 * 
 * @return double 
 */
double Solucion::recalcularFuncionObjetivoCompleta() {
  double costeFijoDeAperturaTotalReal = 0.0;
  double costeTrasporteTotalReal = 0.0;
  for (int instalacion = 0; instalacion < this->instancia_.getNumeroDeInstalaciones(); ++instalacion) {
    if (instalacionesAbiertas_[instalacion] == true) {
      costeFijoDeAperturaTotalReal += double(this->instancia_.getCosteDeApertura(instalacion));
    }
  }
  for (int cliente = 0; cliente < this->fraccionDemandaAsignada_.getNumeroFilas(); ++cliente) {
    for (int instalacion  = 0; instalacion < this->fraccionDemandaAsignada_.getNumeroColumnas(); ++instalacion) {
      double fraccionUsada = this->fraccionDemandaAsignada_.getValor(cliente,instalacion);
      if (fraccionUsada > 0.0) {
        double demandaCubierta = fraccionUsada * this->instancia_.getDemandaDelCliente(cliente);
        double costeUnitario = this->instancia_.getCosteDeTransporte(cliente,instalacion);
        costeTrasporteTotalReal += demandaCubierta * costeUnitario;
      }
    }
  }
  double costeTotalReal = costeFijoDeAperturaTotalReal + costeTrasporteTotalReal;
  return costeTotalReal;
}

/**
 * @brief Operador de asignación, que asigna a la solución actual los valores de otra solución dada como parámetro.
 * 
 * @param otraSolucion 
 * @return Solucion& 
 */
Solucion Solucion::operator=(const Solucion& otraSolucion) {
  if (this != &otraSolucion) {
    this->instalacionesAbiertas_ = otraSolucion.instalacionesAbiertas_;
    this->fraccionDemandaAsignada_ = otraSolucion.fraccionDemandaAsignada_;
    this->esClienteAtendidoPor_ = otraSolucion.esClienteAtendidoPor_;

    this->capacidadRestante_ = otraSolucion.capacidadRestante_;
    this->clientesPorInstalacion_ = otraSolucion.clientesPorInstalacion_;
    this->instalacionesDelCliente_ = otraSolucion.instalacionesDelCliente_;
    this->numIncompatiblesEnInstalacion_ = otraSolucion.numIncompatiblesEnInstalacion_;

    this->costeFijoDeAperturaTotal_ = otraSolucion.costeFijoDeAperturaTotal_;
    this->costeTransporteTotal_ = otraSolucion.costeTransporteTotal_;
    this->costeTotal_ = otraSolucion.costeTotal_;
  }
  return *this;
}

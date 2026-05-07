/**
 * @file SistemaPago.hpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Declaración de la clase SistemaPago.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Define la clase encargada de gestionar las recargas de saldo 
 * de los clientes mediante una cola concurrente, utilizando exclusión mutua 
 * y variables de condición.
 */

#ifndef SISTEMAPAGO_HPP
#define SISTEMAPAGO_HPP // Me pone los includes si no estan hechos

#include <mutex>
#include <condition_variable>
#include <queue>

class Cliente;

class SistemaPago
{
private:
    std::mutex mtx;
    std::condition_variable cv;

    std::queue<Cliente *> colaPagosClientes;
    bool pagando = true;

public:
    void request_payment(Cliente *c);
    void hilo_sistema_pago();
    void stop();
};

#endif
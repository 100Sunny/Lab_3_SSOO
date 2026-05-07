/**
 * @file SistemaPago.cpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Implementación del sistema de pagos y recargas concurrentes.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Implementa la lógica para gestionar la cola de pagos 
 * de los clientes utilizando variables de condición y exclusión mutua. 
 * Simula el tiempo de recarga y actualiza el saldo del cliente.
 */

#include "SistemaPago.hpp"
#include "Cliente.hpp"
#include <iostream>
#include <thread>
#include <chrono>

extern std::mutex mtx_cout;

// Constantes para evitar valores numéricos directos en el código
const int TIEMPO_RECARGA_MS = 500;
const int CANTIDAD_RECARGA = 10;

void SistemaPago::request_payment(Cliente *c)
{
    std::unique_lock<std::mutex> lock(mtx);

    colaPagosClientes.push(c);
    cv.notify_one();

    // Esperar a que se recargue saldo
    c->waiting_payment = true;
    cv.wait(lock, [&]()
            {
                return !c->waiting_payment; // Hasta que no se recargue el pago no pasa
            });
}

void SistemaPago::hilo_sistema_pago()
{
    while (pagando)
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [&]()
                { return !colaPagosClientes.empty() || !pagando; });

        if (!pagando)
            break;

        Cliente *c = colaPagosClientes.front();
        colaPagosClientes.pop();

        lock.unlock();

        // Simular pago
        std::this_thread::sleep_for(std::chrono::milliseconds(TIEMPO_RECARGA_MS));
        {
            std::lock_guard<std::mutex> lock(mtx_cout);
            std::cout << "Cliente " << c->id << " recargando saldo..." << std::endl;
        }

        c->dineroBanco += CANTIDAD_RECARGA; // recarga

        lock.lock();
        c->waiting_payment = false;
        cv.notify_all();
    }
}

void SistemaPago::stop()
{
    pagando = false;
    cv.notify_all();
}
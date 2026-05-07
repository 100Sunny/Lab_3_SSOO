/**
 * @file Servidor.hpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Declaración de la clase Servidor y variables de sincronización.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Define la estructura del servidor encargado de gestionar 
 * la concurrencia de los clientes usando mutex y variables de condición, 
 * llevando el control del límite de clientes buscando simultáneamente.
 */

#include "Servidor.hpp"
#include <iostream>

extern std::mutex mtx_cout;

Servidor::Servidor(int max_clients) {
    max_buscando = max_clients;
}

void Servidor::request_access(TipoCliente type, int id) {
    std::unique_lock<std::mutex> lock(mtx);

    // Marcar que está esperando
    if (type == TipoCliente::CUENTA_GRATUITA)
        waiting_free++;
    else if (type == TipoCliente::PREMIUM_LIMITADO)
        waiting_limitado++;
    else
        waiting_ilimitado++;

    cv.wait(lock, [&]() {
        // Hay hueco
        if (buscando >= max_buscando){
            std::cout << "El cliente " << id << " esta esperando a que haya hueco para buscar la palabra."<< std::endl;
            return false;
        }

        int cycle = clientes_atendidos % 10;

        bool hayPremium = (waiting_ilimitado + waiting_limitado) > 0;

        // GRATIS → solo entra en 2 de cada 10
        if (type == TipoCliente::CUENTA_GRATUITA) {
            if (cycle < 8 && hayPremium) {
                std::cout << "Cliente " << id << " espera (80/20 favorece premium)" << std::endl;
                return false;
            }
        }else {
            if (cycle >= 8 && waiting_free > 0){
                std::cout << "Cliente " << id << " espera (80/20 deja pasar free)" << std::endl;
                return false;
            }
        }

        return true;
    });// La condicion del cv

    // Si cumple la cv entra
    buscando++;
    clientes_atendidos++;
{
    std::lock_guard<std::mutex> lock(mtx_cout);
    std::cout << "El cliente " << id << "(" << type << ")" << " esta siendo atendido." << std::endl;
}
    if (type == TipoCliente::CUENTA_GRATUITA)
        waiting_free--;
    else if (type == TipoCliente::PREMIUM_LIMITADO)
        waiting_limitado--;
    else
        waiting_ilimitado--;
}

void Servidor::release_access(int id) {
    std::unique_lock<std::mutex> lock(mtx);

    buscando--;
{
    std::lock_guard<std::mutex> lock(mtx_cout);
    std::cout << "Cliente " << id << " sale" << std::endl;
}

    cv.notify_all(); // despierta a todos para reevaluar el cv
}
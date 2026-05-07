/**
 * @file main.cpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Punto de entrada del programa SSOOIIGLE.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Inicializa el sistema de pago, el servidor y crea los 
 * hilos que simulan a los clientes con sus diferentes tipos de cuenta 
 * y saldos iniciales generados de forma aleatoria.
 */

#include <iostream>
#include <thread>
#include <vector>
#include <exception>
#include "Cliente.hpp"
#include "SistemaPago.hpp"
#include "Servidor.hpp"

// Declaración de constantes para evitar "magic numbers"
const int MAX_CLIENTES_BUSQUEDA = 5;
const int TOTAL_CLIENTES = 2;
const int MAX_SALDO_INICIAL = 3;
const int NUM_TIPOS_CUENTA = 3;
const int OFFSET_ID_CLIENTE = 1;
const int INDICE_CUENTA_GRATUITA = 0;
const int INDICE_PREMIUM_LIMITADO = 1;

SistemaPago payment;
Servidor servidor(MAX_CLIENTES_BUSQUEDA); // max clintes que pueden buscar
std::mutex mtx_cout;

int main()
{
    srand(time(NULL));

    try
    {
        std::thread hilo_pago(&SistemaPago::hilo_sistema_pago, &payment);

        std::vector<std::thread> clientes;
        int num_clientes = TOTAL_CLIENTES;
        std::vector<Cliente> c(num_clientes);

        for (int i = 0; i < num_clientes; i++)
        {
            c[i].id = i + OFFSET_ID_CLIENTE;
            c[i].dineroBanco = rand() % MAX_SALDO_INICIAL;

            int r = rand() % NUM_TIPOS_CUENTA;

            if (r == INDICE_CUENTA_GRATUITA)
                c[i].type = TipoCliente::CUENTA_GRATUITA;
            else if (r == INDICE_PREMIUM_LIMITADO)
                c[i].type = TipoCliente::PREMIUM_LIMITADO;
            else
                c[i].type = TipoCliente::PREMIUM_ILIMITADO;

            clientes.emplace_back(&Cliente::run, &c[i]);
        }

        for (int i = 0; i < num_clientes; i++)
        {
            if (clientes[i].joinable())
            {
                clientes[i].join();
            }
        }

        payment.stop();
        if (hilo_pago.joinable())
        {
            hilo_pago.join();
        }
    }
    catch (const std::system_error &e)
    {
        std::cerr << "Error del sistema (posible fallo al crear hilos): " << e.what() << std::endl;
        return 1;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Excepción estándar capturada en main: " << e.what() << std::endl;
        return 1;
    }
    catch (...)
    {
        std::cerr << "Excepción desconocida capturada en main." << std::endl;
        return 1;
    }

    std::cout << "FIN" << std::endl;
    return 0;
}
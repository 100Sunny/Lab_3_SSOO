#include "Cliente.hpp"
#include "SistemaPago.hpp"
#include "Servidor.hpp"
#include "Buscador.hpp"

#include <iostream>
#include <atomic>
#include <thread>
#include <chrono>
#include <random>
#include <string>
#include <fstream>

extern SistemaPago payment;
extern Servidor servidor;
extern std::mutex mtx_cout;

const int LIMITE_FREE = 100000;

static const std::vector<std::string> diccionario = {
    "hola", "adios", "casa", "perro", "gato",
    "leyes", "cliente", "pago", "trabajo", "papa"};

static const std::vector<std::string> libros = {
    "17 LEYES DEL TRABAJO EN EQUIPO.txt",
    "21 LEYES DEL LIDERAZGO - JOHN C. MAXWELL.txt",
    "25 MANERAS DE GANARSE A LA GENTE - .txt",
    "Abe Shana - La última sirena.txt",
    "ACTITUD DE VENCEDOR - JOHN C. MAXWELL.txt",
    "El Oro Y La Ceniza - Abecassis Eliette .txt",
    "SEAMOS PERSONAS DE INFLUENCIA - JOHN MAXWELL.txt",
    "VIVE TU SUEÑO - JOHN MAXWELL.txt"};

int calcular_linea_inicial(const std::string &ruta, long offset)
{
    std::ifstream f(ruta, std::ios::binary);
    int lineas = 1;
    char c;
    for (long i = 0; i < offset && f.get(c); ++i)
    {
        if (c == '\n')
            lineas++;
    }
    return lineas;
}

void Cliente::run()
{

    {
        std::lock_guard<std::mutex> lock(mtx_cout);
        std::cout << "CLIENTE " << id << ": esperando servidor" << std::endl;
    }

    servidor.request_access(type, id);

    auto start_time = std::chrono::high_resolution_clock::now();

    {
        std::lock_guard<std::mutex> lock(mtx_cout);
        std::cout << "CLIENTE " << id << ": BUSCANDO..." << std::endl;
    }

    for (int i = 0; i < 2; i++) // número de libros por cliente
    {
        std::string palabra = diccionario[rand() % diccionario.size()];
        std::string archivo = libros[rand() % libros.size()];

        std::string ruta = "libros/" + archivo;
        std::ifstream file_size_checker(ruta, std::ios::binary | std::ios::ate);
        std::streamsize total_bytes = file_size_checker.tellg(); // Obtiene el tamaño total
        file_size_checker.close();

        int mitad = total_bytes / 2;
        int l_inicio_h2 = calcular_linea_inicial("libros/" + archivo, mitad);

        std::atomic<int> palabras_procesadas(0);
        std::atomic<bool> stop_flag(false);

        Buscador b1, b2;

        std::thread t1(&Buscador::buscar_palabra, &b1, palabra, archivo, 0, mitad, 1, id, type, &palabras_procesadas, LIMITE_FREE, &stop_flag);
        std::thread t2(&Buscador::buscar_palabra, &b2, palabra, archivo, mitad, total_bytes, l_inicio_h2, id, type, &palabras_procesadas, LIMITE_FREE, &stop_flag);

        t1.join();
        t2.join();

        {
            std::lock_guard<std::mutex> lock(mtx_cout);

            std::cout << "CLIENTE " << id << " procesando libro: [" << archivo << "]" << std::endl;
            std::cout << "Palabra buscada: \"" << palabra << "\"" << std::endl;

            // Imprimir resultados del Hilo 1
            for (auto &r : b1.encontrado)
            {
                std::cout << "[Cliente " << id << " | Hilo 1 | Línea " << r.linea << "]: "
                          << "... " << r.anterior << " " << palabra << " " << r.posterior << " ..." << std::endl;
            }

            // Imprimir resultados del Hilo 2
            for (auto &r : b2.encontrado)
            {
                std::cout << "[Cliente " << id << " | Hilo 2 | Línea " << r.linea << "]: "
                          << "... " << r.anterior << " " << palabra << " " << r.posterior << " ..." << std::endl;
            }
        }

        if (type == TipoCliente::PREMIUM_LIMITADO)
        {
            dineroBanco--;

            if (dineroBanco <= 0)
            {
                {
                    std::lock_guard<std::mutex> lock(mtx_cout);
                    std::cout << "Cliente " << id << " sin saldo → recargando...\n";
                }

                payment.request_payment(this);
            }
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duracion = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    {
        std::lock_guard<std::mutex> lock(mtx_cout);
        std::cout << "CLIENTE " << id << " tiempo: " << duracion.count() << " ms\n";
    }

    servidor.release_access(id);

    {
        std::lock_guard<std::mutex> lock(mtx_cout);
        std::cout << "CLIENTE " << id << ": termina\n";
    }
}
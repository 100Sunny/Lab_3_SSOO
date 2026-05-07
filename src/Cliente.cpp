/**
 * @file Cliente.cpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Implementación de la rutina del cliente.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Define la ejecución de los hilos cliente, la solicitud 
 * de acceso al servidor, el lanzamiento de los hilos de búsqueda (Buscador) 
 * de forma simultánea en múltiples libros y la gestión del saldo mediante 
 * el Sistema de Pago para clientes limitados.
 */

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
#include <exception>
#include <vector>
#include <memory>
#include <set>
#include <algorithm>
#include <cctype>

extern SistemaPago payment;
extern Servidor servidor;
extern std::mutex mtx_cout;

// Constantes de configuración general
const int LIMITE_FREE = 100000;
const int NUM_BUSQUEDAS_POR_CLIENTE = 2; 
const int SALDO_MINIMO = 0;              
const int DIVISOR_MITADES = 2;           
const size_t INDICE_INICIAL_LIBROS = 0;  
const int INICIO_LIBRO = 0;              
const int LINEA_INICIAL_DEFECTO = 1;     

// Constantes para la generación automática del diccionario
const size_t TAMANO_MINIMO_PALABRA = 7;
const size_t TAMANO_DICCIONARIO = 100;

static const std::vector<std::string> libros = {
    "17 LEYES DEL TRABAJO EN EQUIPO.txt",
    "21 LEYES DEL LIDERAZGO - JOHN C. MAXWELL.txt",
    "25 MANERAS DE GANARSE A LA GENTE - .txt",
    "Abe Shana - La última sirena.txt",
    "ACTITUD DE VENCEDOR - JOHN C. MAXWELL.txt",
    "El Oro Y La Ceniza - Abecassis Eliette .txt",
    "SEAMOS PERSONAS DE INFLUENCIA - JOHN MAXWELL.txt",
    "VIVE TU SUEÑO - JOHN MAXWELL.txt"};

// Función auxiliar para limpiar puntuación (aislada para Cliente.cpp)
std::string limpiar_palabra_diccionario(std::string s)
{
    s.erase(std::remove_if(s.begin(), s.end(), ::ispunct), s.end());
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// Generador automático del diccionario a partir de los libros
std::vector<std::string> generar_diccionario(const std::vector<std::string> &lista_libros, size_t cantidad)
{
    std::set<std::string> palabras_unicas;
    
    for (size_t i = INDICE_INICIAL_LIBROS; i < lista_libros.size(); i++)
    {
        std::ifstream f("libros/" + lista_libros[i]);
        if (!f.is_open()) continue;

        std::string palabra;
        while (f >> palabra)
        {
            std::string limpia = limpiar_palabra_diccionario(palabra);
            
            if (limpia.length() > TAMANO_MINIMO_PALABRA)
            {
                palabras_unicas.insert(limpia);
                if (palabras_unicas.size() >= cantidad)
                {
                    break;
                }
            }
        }
        if (palabras_unicas.size() >= cantidad)
        {
            break;
        }
    }
    
    // Si no se encontraron suficientes, devuelve las que haya
    return std::vector<std::string>(palabras_unicas.begin(), palabras_unicas.end());
}

// Inicialización dinámica: se llama a la función al cargar el programa
static const std::vector<std::string> diccionario = generar_diccionario(libros, TAMANO_DICCIONARIO);

int calcular_linea_inicial(const std::string &ruta, long offset)
{
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) 
    {
        throw std::runtime_error("No se pudo abrir el archivo para calcular la línea inicial: " + ruta);
    }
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

    for (int i = 0; i < NUM_BUSQUEDAS_POR_CLIENTE; i++) // número de libros por cliente (ahora iteraciones de búsqueda masiva)
    {
        // Se escoge una palabra aleatoria del diccionario autogenerado
        std::string palabra = diccionario[rand() % diccionario.size()];
        
        std::atomic<int> palabras_procesadas(0);
        std::atomic<bool> stop_flag(false);

        std::vector<std::thread> hilos_busqueda;
        
        std::vector<std::unique_ptr<Buscador>> buscadores_h1;
        std::vector<std::unique_ptr<Buscador>> buscadores_h2;
        std::vector<std::string> libros_procesados; 

        // Bucle para lanzar búsquedas en todos los libros simultáneamente
        for (size_t j = INDICE_INICIAL_LIBROS; j < libros.size(); j++)
        {
            std::string archivo = libros[j];
            try
            {
                std::string ruta = "libros/" + archivo;
                std::ifstream file_size_checker(ruta, std::ios::binary | std::ios::ate);
                
                if (!file_size_checker.is_open())
                {
                    throw std::runtime_error("Error al abrir el archivo: " + ruta);
                }
                
                std::streamsize total_bytes = file_size_checker.tellg(); 
                file_size_checker.close();

                int mitad = total_bytes / DIVISOR_MITADES;
                int l_inicio_h2 = calcular_linea_inicial(ruta, mitad);

                // Instanciar los buscadores para este libro concreto
                buscadores_h1.push_back(std::make_unique<Buscador>());
                buscadores_h2.push_back(std::make_unique<Buscador>());
                libros_procesados.push_back(archivo);

                // Lanzar los hilos
                hilos_busqueda.emplace_back(&Buscador::buscar_palabra, buscadores_h1.back().get(), palabra, archivo, INICIO_LIBRO, mitad, LINEA_INICIAL_DEFECTO, id, type, &palabras_procesadas, LIMITE_FREE, &stop_flag);
                hilos_busqueda.emplace_back(&Buscador::buscar_palabra, buscadores_h2.back().get(), palabra, archivo, mitad, total_bytes, l_inicio_h2, id, type, &palabras_procesadas, LIMITE_FREE, &stop_flag);
            }
            catch (const std::exception &e)
            {
                std::lock_guard<std::mutex> lock(mtx_cout);
                std::cerr << "[Cliente " << id << "] Error preparando libro " << archivo << ": " << e.what() << std::endl;
            }
        }

        // Esperar a que TODOS los hilos de todos los libros terminen su búsqueda
        for (auto &t : hilos_busqueda)
        {
            if (t.joinable()) t.join();
        }

        // Imprimir resultados centralizados
        {
            std::lock_guard<std::mutex> lock(mtx_cout);

            std::cout << "CLIENTE " << id << " finalizó búsqueda de: \"" << palabra << "\" en TODOS los libros." << std::endl;

            for (size_t k = INDICE_INICIAL_LIBROS; k < libros_procesados.size(); k++)
            {
                for (auto &r : buscadores_h1[k]->encontrado)
                {
                    std::cout << "[Cliente " << id << " | " << libros_procesados[k] << " | Hilo 1 | Línea " << r.linea << "]: "
                              << "... " << r.anterior << " " << palabra << " " << r.posterior << " ..." << std::endl;
                }
                for (auto &r : buscadores_h2[k]->encontrado)
                {
                    std::cout << "[Cliente " << id << " | " << libros_procesados[k] << " | Hilo 2 | Línea " << r.linea << "]: "
                              << "... " << r.anterior << " " << palabra << " " << r.posterior << " ..." << std::endl;
                }
            }
        }

        if (type == TipoCliente::PREMIUM_LIMITADO)
        {
            dineroBanco--;

            if (dineroBanco <= SALDO_MINIMO)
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
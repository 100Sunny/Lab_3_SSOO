/**
 * @file Buscador.cpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Implementación mejorada con saltos de bytes (seekg) y normalización.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Implementa la lógica de apertura del fichero, salto de líneas,
 * búsqueda de la palabra y extracción de las palabras anterior y posterior.
 * Hace uso de std::mutex y std::lock_guard para garantizar la exclusión 
 * mutua al escribir en el vector de resultados del cliente.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <mutex>

#include "Cliente.hpp" 
#include "Resultado.hpp"
#include "Buscador.hpp"

extern std::mutex mtx_cout;

std::string limpiar_palabra(std::string s)
{
    // Quitar signos de puntuación (,.¡!¿?() etc.)
    s.erase(std::remove_if(s.begin(), s.end(), ::ispunct), s.end());

    // Pasar a minúsculas
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);

    return s;
}

void Buscador::buscar_palabra(std::string palabra, std::string archivo, int inicio, int fin, int linea_base, int id, TipoCliente type, std::atomic<int> *contador, int limite, std::atomic<bool> *stop_flag)
{
    this->start = inicio;
    this->end = fin;
    this->id = id;

    try
    {
        std::string ruta = "libros/" + archivo;
        std::ifstream fichero(ruta, std::ios::binary); // Abrir en binario para tellg preciso

        if (!fichero.is_open())
        {
            std::cerr << "Error: No se pudo abrir el archivo en la ruta: " << ruta << std::endl;
            return;
        }

        fichero.seekg(inicio);
        std::string linea;
        int num_linea = linea_base;

        if (inicio != 0)
        {
            if (std::getline(fichero, linea))
            {
                num_linea++;
            }
        }

        std::string palabra_objetivo_limpia = limpiar_palabra(palabra);

        // Procesamos líneas MIENTRAS no hayamos superado el offset de fin
        // tellg() nos dice en qué byte estamos actualmente
        while (fichero.tellg() != -1 && fichero.tellg() <= fin && std::getline(fichero, linea))
        {
            if (stop_flag->load())
                return;
            std::istringstream iss(linea); // Divide la línea en palabras
            std::string palabra_actual;
            std::vector<std::string> palabras;

            // Lee cada palabra de la línea
            while (iss >> palabra_actual)
            {
                if (type == TipoCliente::CUENTA_GRATUITA)
                {
                    if (contador->fetch_add(1) >= limite)
                    {
                        // Solo el primer hilo que detecta el límite imprime el mensaje
                        if (!stop_flag->exchange(true))
                        {
                            std::lock_guard<std::mutex> lock(mtx_cout);
                            std::cout << "[Cliente " << id << "] LIMITE FREE alcanzado -> Deteniendo búsqueda.\n";
                        }
                        return;
                    }
                }

                palabras.push_back(palabra_actual);
            }

            for (size_t i = 0; i < palabras.size(); i++)
            {
                if (limpiar_palabra(palabras[i]) == palabra_objetivo_limpia)
                {
                    Resultado r;
                    r.linea = num_linea;

                    // Palabra anterior
                    if (i > 0)
                        r.anterior = limpiar_palabra(palabras[i - 1]);
                    else
                        r.anterior = "";

                    // Palabra posterior
                    if (i + 1 < palabras.size())
                        r.posterior = limpiar_palabra(palabras[i + 1]);
                    else
                        r.posterior = "";

                    encontrado.push_back(r);
                }
            }

            num_linea++;
            if (stop_flag->load())
                return;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error en buscador: "
                  << e.what() << std::endl;
    }
}
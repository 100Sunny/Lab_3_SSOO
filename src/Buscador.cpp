#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Buscador.hpp"

/**
 * @file Buscador.cpp
 * @brief Implementación de la clase Buscador encargada de buscar palabras en un archivo.
 * 
 * Cada objeto Buscador es ejecutado por un hilo y procesa un rango concreto de líneas del archivo, en busca de la palabra seleccionada, 
 * cuando la encuetra la guarda en un objeto resultado.
 */

void Buscador::buscar_palabra(std::string palabra, std::string archivo, int inicio, int fin, int id)
{
    this->start = inicio;
    this->end = fin;
    this->id = id;

    std::string carpeta = "libros/" ;
    std::string libro = carpeta + archivo;

    std::ifstream fichero(libro);
    if (!fichero.is_open())
    {
        std::cerr << "Error: No se pudo abrir el archivo en la ruta: " << libro << std::endl;
        return;
    }

    std::string linea;
    int num_linea = 0;

    while (std::getline(fichero, linea))
    {

        if (num_linea >= inicio && num_linea <= fin)
        {

            std::istringstream iss(linea); // Divide la línea en palabras
            std::string palabra_actual;
            std::string anterior = "";

            while (iss >> palabra_actual)
            { // Lee cada palabra de la línea

                if (palabra_actual == palabra)
                {

                    std::string posterior;
                    iss >> posterior; // Lee la palabra posterior a la encontrada

                    Resultado r;
                    r.linea = num_linea;
                    r.anterior = anterior;
                    r.posterior = posterior;

                    encontrado.push_back(r);
                }

                anterior = palabra_actual;
            }
        }

        num_linea++;
    }
}
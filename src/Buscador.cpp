#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Buscador.hpp"
#include <algorithm>
#include <cctype>    

std::string limpiar_palabra(std::string s)
{
    //Quitar signos de puntuación (,.¡!¿?() etc.)
    s.erase(std::remove_if(s.begin(), s.end(), ::ispunct), s.end());

    //Pasar a minúsculas
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);

    return s;
}

void Buscador::buscar_palabra(std::string palabra, std::string archivo, int inicio, int fin, int linea_base, int id)
{
    this->start = inicio;
    this->end = fin;
    this->id = id;

    try {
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

        if (inicio != 0) {
            if (std::getline(fichero, linea)) {
                num_linea++; 
            }
        }

        std::string palabra_objetivo_limpia = limpiar_palabra(palabra);

        // Procesamos líneas MIENTRAS no hayamos superado el offset de fin
        // tellg() nos dice en qué byte estamos actualmente
        while (fichero.tellg() != -1 && fichero.tellg() <= fin && std::getline(fichero, linea))
        {
                std::istringstream iss(linea); // Divide la línea en palabras
                std::string palabra_actual;
                std::vector<std::string> palabras;

                // Lee cada palabra de la línea
                while (iss >> palabra_actual)
                { 
                    palabras.push_back(palabra_actual);
                }
                
                for(size_t i = 0; i<palabras.size(); i++){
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

        }

    }catch (const std::exception& e) {
        std::cerr << "Error en buscador (cliente " << id << "): "
                  << e.what() << std::endl;
    }

}
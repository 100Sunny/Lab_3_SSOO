/**
 * @file Buscador.hpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Declaración de la clase Buscador.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Define la clase Buscador, encargada de almacenar el 
 * estado de los hilos de búsqueda (límites, id, resultados encontrados) 
 * y declara la función principal de búsqueda concurrente de palabras.
 */

#ifndef BUSCADOR_HPP
#define BUSCADOR_HPP

#include <vector>
#include <string>
#include <atomic>
#include "Cliente.hpp"
#include "Resultado.hpp"

class Buscador
{
public:
    int id, start, end;
    std::vector<Resultado> encontrado;

    void buscar_palabra(std::string palabra, std::string archivo, int inicio, int fin, int linea_base, int id, TipoCliente type, std::atomic<int> *contador, int limite, std::atomic<bool> *stop_flag);
};

#endif
/**
 * @file Resultado.hpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Declaración de la clase Resultado.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Define la estructura de datos encargada de almacenar 
 * la información de cada coincidencia encontrada por el buscador, 
 * guardando el número de línea, así como la palabra anterior y posterior.
 */

#ifndef RESULTADO_HPP
#define RESULTADO_HPP

#include <string>

class Resultado
{
public:
    int linea;
    std::string anterior, posterior;
};

#endif
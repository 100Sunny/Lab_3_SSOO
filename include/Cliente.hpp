/**
 * @file Cliente.hpp
 * @author Sergio Alcaide Nieto & Marta Roiloa García
 * @date Abril 2026
 * @brief Declaración de la clase Cliente y el enumerado TipoCliente.
 * * Asignatura: Sistemas Operativos II
 * Práctica 3: Programación Multihilo - Buscador SSOOIIGLE
 * * Descripción: Define la entidad Cliente, sus tipos de cuenta, saldo 
 * y la cabecera de la rutina de ejecución de su hilo principal. Incluye
 * la sobrecarga del operador de inserción para poder imprimir el tipo de cuenta.
 */

#ifndef CLIENTE_HPP
#define CLIENTE_HPP // Me pone los includes si no estan hechos

#include <string>
#include <ostream>

enum class TipoCliente
{
    CUENTA_GRATUITA,
    PREMIUM_LIMITADO,
    PREMIUM_ILIMITADO
};

inline std::ostream &operator<<(std::ostream &os, TipoCliente t)
{
    switch (t)
    {
    case TipoCliente::CUENTA_GRATUITA:
        return os << "CUENTA_GRATUITA";
    case TipoCliente::PREMIUM_LIMITADO:
        return os << "PREMIUM_LIMITADO";
    case TipoCliente::PREMIUM_ILIMITADO:
        return os << "PREMIUM_ILIMITADO";
    default:
        return os << "UNKNOWN";
    }
}

class Cliente
{
public:
    int id;
    TipoCliente type;
    int dineroBanco;
    std::string word;

    bool waiting_payment = false;

    void run(); // función principal del hilo
};
#endif
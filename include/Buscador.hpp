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
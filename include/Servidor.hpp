#ifndef SERVIDOR_HPP
#define SERVIDOR_HPP // Me pone los includes si no estan hechos

#include <mutex>
#include <condition_variable>
#include "Cliente.hpp"

class Servidor
{
private:
    std::mutex mtx;
    std::condition_variable cv;

    int buscando = 0;
    int max_buscando;

    int waiting_ilimitado = 0;
    int waiting_limitado = 0;
    int waiting_free = 0;

    int clientes_atendidos = 0;

public:
    Servidor(int max_clients);

    void request_access(TipoCliente type, int id);
    void release_access(int id);
};

#endif
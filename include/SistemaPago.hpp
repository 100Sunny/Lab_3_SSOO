#ifndef SISTEMAPAGO_HPP
#define SISTEMAPAGO_HPP // Me pone los includes si no estan hechos

#include <mutex>
#include <condition_variable>
#include <queue>

class Cliente;

class SistemaPago
{
private:
    std::mutex mtx;
    std::condition_variable cv;

    std::queue<Cliente *> colaPagosClientes;
    bool pagando = true;

public:
    void request_payment(Cliente *c);
    void hilo_sistema_pago();
    void stop();
};

#endif
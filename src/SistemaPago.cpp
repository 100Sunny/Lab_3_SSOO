#include "SistemaPago.hpp"
#include "Cliente.hpp"
#include <iostream>
#include <thread>

extern std::mutex mtx_cout;

void SistemaPago::request_payment(Cliente *c)
{
    std::unique_lock<std::mutex> lock(mtx);

    colaPagosClientes.push(c);
    cv.notify_one();

    // Esperar a que se recargue saldo
    c->waiting_payment = true;
    cv.wait(lock, [&]()
            {
                return !c->waiting_payment; // Hasta que no se recargue el pago no pasa
            });
}

void SistemaPago::hilo_sistema_pago()
{
    while (pagando)
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [&]()
                { return !colaPagosClientes.empty() || !pagando; });

        if (!pagando)
            break;

        Cliente *c = colaPagosClientes.front();
        colaPagosClientes.pop();

        lock.unlock();

        // Simular pago
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        {
            std::lock_guard<std::mutex> lock(mtx_cout);
            std::cout << "Cliente " << c->id << " recargando saldo..." << std::endl;
        }

        c->dineroBanco += 10; // recarga

        lock.lock();
        c->waiting_payment = false;
        cv.notify_all();
    }
}

void SistemaPago::stop()
{
    pagando = false;
    cv.notify_all();
}
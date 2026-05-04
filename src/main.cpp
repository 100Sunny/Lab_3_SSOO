#include <iostream>
#include <thread>
#include <vector>
#include "Cliente.hpp"
#include "SistemaPago.hpp"
#include "Servidor.hpp"

SistemaPago payment;
Servidor servidor(2); // max clintes que pueden buscar
std::mutex mtx_cout;

int main()
{
    srand(time(NULL));

    std::thread hilo_pago(&SistemaPago::hilo_sistema_pago, &payment);

    std::vector<std::thread> clientes;
    int num_clientes = 5;
    std::vector<Cliente> c(num_clientes);

    for (int i = 0; i < num_clientes; i++)
    {
        c[i].id = i + 1;
        c[i].dineroBanco = rand() % 3;

        int r = rand() % 3;

        if (r == 0)
            c[i].type = TipoCliente::CUENTA_GRATUITA;
        else if (r == 1)
            c[i].type = TipoCliente::PREMIUM_LIMITADO;
        else
            c[i].type = TipoCliente::PREMIUM_ILIMITADO;

        clientes.emplace_back(&Cliente::run, &c[i]);
    }

    for (int i = 0; i < num_clientes; i++)
        clientes[i].join();

    payment.stop();
    hilo_pago.join();

    std::cout << "FIN" << std::endl;
    return 0;
}
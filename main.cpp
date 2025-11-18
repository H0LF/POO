#include "Simulador.h"
#include "GestorComandos.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "===========================================\n";
    std::cout << "  SIMULADOR DE JARDIM - POO 2025/26\n";
    std::cout << "  Meta 1: Validacao de Comandos\n";
    std::cout << "===========================================\n\n";

    GestorComandos gestor;
    bool continuar = true;

    std::cout << "Digite 'fim' para sair.\n";
    std::cout << "Digite 'executa <ficheiro>' para executar comandos de um ficheiro.\n\n";

    while (continuar) {
        std::cout << "> ";
        std::string linha;
        if (!std::getline(std::cin, linha)) break;

        bool sair = false;
        gestor.processarComando(linha, sair);
        if (sair) continuar = false;
        std::cout << "\n";
    }

    std::cout << "\nEncerrando simulador...\nAdeus!\n";
    return 0;
}

#ifndef GESTORCOMANDOS_H
#define GESTORCOMANDOS_H

#include <string>
#include <vector>
#include <map>

class Jardim;

class GestorComandos {
private:
    Jardim* jardim;
    std::map<std::string, Jardim*> copias; // Para grava/recupera/apaga
    bool jardimCriado;

    // Helpers de parsing
    std::vector<std::string> dividirComando(const std::string& linha);
    bool validarPosicao(const std::string& pos, char& linha, char& coluna);
    bool validarInteiro(const std::string& str, int& valor);

    // Comandos
    void cmdJardim(const std::vector<std::string>& params);
    void cmdAvanca(const std::vector<std::string>& params);
    void cmdLplantas();
    void cmdLplanta(const std::vector<std::string>& params);
    void cmdLarea();
    void cmdLsolo(const std::vector<std::string>& params);
    void cmdLferr();
    void cmdColhe(const std::vector<std::string>& params);
    void cmdPlanta(const std::vector<std::string>& params);
    void cmdLarga();
    void cmdPega(const std::vector<std::string>& params);
    void cmdCompra(const std::vector<std::string>& params);
    void cmdMovimento(char direcao);
    void cmdEntra(const std::vector<std::string>& params);
    void cmdSai();
    void cmdGrava(const std::vector<std::string>& params);
    void cmdRecupera(const std::vector<std::string>& params);
    void cmdApaga(const std::vector<std::string>& params);
    void cmdExecuta(const std::vector<std::string>& params);
    void cmdAjuda();
    void executarFicheiro(const std::string& nomeFicheiro);

public:
    GestorComandos();
    ~GestorComandos();

    bool processarComando(const std::string& linha, bool& sair);
};

#endif
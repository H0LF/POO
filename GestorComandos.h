#ifndef GESTORCOMANDOS_H
#define GESTORCOMANDOS_H

#include <string>
#include <vector>

class Jardim;

class GestorComandos {
private:
    Jardim* jardim;

    std::vector<std::string> dividirComando(const std::string& linha);
    bool validarPosicao(const std::string& pos, char& linha, char& coluna);
    bool validarTipoPlanta(const std::string& tipo, char& tipoPlanta);
    bool validarTipoFerramenta(const std::string& tipo, char& tipoFerr);
    bool validarInteiro(const std::string& str, int& valor);
    bool validarDirecao(const std::string& dir, char& direcao);

    bool executarJardim(const std::vector<std::string>& params);
    bool executarAvanca(const std::vector<std::string>& params);
    bool executarLplantas(const std::vector<std::string>& params);
    bool executarLplanta(const std::vector<std::string>& params);
    bool executarLarea(const std::vector<std::string>& params);
    bool executarLsolo(const std::vector<std::string>& params);
    bool executarLferr(const std::vector<std::string>& params);
    bool executarColhe(const std::vector<std::string>& params);
    bool executarPlanta(const std::vector<std::string>& params);
    bool executarLarga(const std::vector<std::string>& params);
    bool executarPega(const std::vector<std::string>& params);
    bool executarCompra(const std::vector<std::string>& params);
    bool executarMovimento(const std::vector<std::string>& params);
    bool executarEntra(const std::vector<std::string>& params);
    bool executarSai(const std::vector<std::string>& params);
    bool executarGrava(const std::vector<std::string>& params);
    bool executarRecupera(const std::vector<std::string>& params);
    bool executarApaga(const std::vector<std::string>& params);
    bool executarExecuta(const std::vector<std::string>& params);
    bool executarFicheiro(const std::string& nomeFicheiro);
    bool executarColetar(const std::vector<std::string>& params);

public:
    GestorComandos();
    ~GestorComandos();

    bool processarComando(const std::string& linha, bool& sair);
};

#endif
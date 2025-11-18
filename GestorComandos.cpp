#include "GestorComandos.hpp"
#include <iostream>

GestorComandos::GestorComandos() {}

bool GestorComandos::validarInteiro(const std::string& str, int& valor) {
    std::stringstream ss(str);
    return (ss >> valor && valor >= 0);
}

bool GestorComandos::validarCoordenadas(const std::string& str, int& l, int& c) {
    if (str.size() < 2) return false;

    char linhaChar = toupper(str[0]);
    if (linhaChar < 'A' || linhaChar > 'Z') return false;

    std::string colunaStr = str.substr(1);
    if (!validarInteiro(colunaStr, c)) return false;

    l = linhaChar - 'A';
    return true;
}

bool GestorComandos::validarDirecao(const std::string& str, char& direcao) {
    if (str.size() != 1) return false;
    direcao = toupper(str[0]);
    return (direcao == 'N' || direcao == 'S' || direcao == 'E' || direcao == 'O');
}

bool GestorComandos::validarPlanta(const std::string& planta) {
    return !planta.empty();
}

// =================== AÇÕES =================== //

void GestorComandos::executarPlanta(const std::vector<std::string>& palavras) {
    if (!jardim) {
        std::cout << "ERRO: Primeiro tens de criar o jardim com 'J <Linhas> <Colunas>'.\n";
        return;
    }

    if (palavras.size() != 3) {
        std::cout << "ERRO: Uso correto: P <Coordenadas> <Planta>\n";
        return;
    }

    int l, c;
    if (!validarCoordenadas(palavras[1], l, c)) {
        std::cout << "ERRO: Coordenadas invalidas.\n";
        return;
    }

    if (!validarPlanta(palavras[2])) {
        std::cout << "ERRO: Nome da planta invalido.\n";
        return;
    }

    if (jardim->plantar(l, c, palavras[2]))
        std::cout << "Planta colocada com sucesso.\n";
    else
        std::cout << "ERRO: Nao foi possivel plantar.\n";
}

void GestorComandos::executarColhe() {
    if (!jardim) {
        std::cout << "Primeiro cria o jardim.\n";
        return;
    }

    if (jardim->colher())
        std::cout << "Planta colhida!\n";
    else
        std::cout << "Nao ha planta para colher aqui.\n";
}

void GestorComandos::executarColetar() {
    if (!jardim) {
        std::cout << "Primeiro cria o jardim.\n";
        return;
    }

    if (jardim->coletar())
        std::cout << "Itens coletados!\n";
    else
        std::cout << "Nada para coletar.\n";
}

void GestorComandos::executarMovimento(char direcao) {
    if (!jardim) {
        std::cout << "Primeiro cria o jardim.\n";
        return;
    }

    if (jardim->moverJardineiro(direcao))
        std::cout << "Movido.\n";
    else
        std::cout << "Movimento invalido.\n";
}

// =================== PARSE DO COMANDO =================== //

void GestorComandos::processarComando(const std::string& linha, bool& sair) {
    std::stringstream ss(linha);
    std::string palavra;
    std::vector<std::string> palavras;

    while (ss >> palavra)
        palavras.push_back(palavra);

    if (palavras.empty()) return;

    char cmd = toupper(palavras[0][0]);

    switch (cmd) {
        case 'J': {
            if (palavras.size() != 3) {
                std::cout << "Uso: J <linhas> <colunas>\n";
                return;
            }
            int l, c;
            if (!validarInteiro(palavras[1], l) || !validarInteiro(palavras[2], c)) {
                std::cout << "Dimensoes invalidas.\n";
                return;
            }
            jardim = std::make_unique<Jardim>(l, c);
            std::cout << "Jardim criado.\n";
            break;
        }

        case 'P':
            executarPlanta(palavras);
            break;

        case 'C':
            executarColhe();
            break;

        case 'T':
            executarColetar();
            break;

        case 'M': {
            if (palavras.size() != 2) {
                std::cout << "Uso: M <N|S|E|O>\n";
                return;
            }
            char d;
            if (!validarDirecao(palavras[1], d)) {
                std::cout << "Direcao invalida.\n";
                return;
            }
            executarMovimento(d);
            break;
        }

        case 'L':
            if (jardim) jardim->mostrar();
            else std::cout << "Cria o jardim primeiro.\n";
            break;

        case 'H':
            listarComandos();
            break;

        case 'S':
            sair = true;
            break;

        default:
            std::cout << "Comando desconhecido.\n";
    }
}

void GestorComandos::listarComandos() const {
    std::cout <<
    "Comandos:\n"
    "J <l> <c>  - Criar jardim\n"
    "P <coord> <planta> - Plantar\n"
    "C - Colher\n"
    "T - Coletar\n"
    "M <N|S|E|O> - Mover jardineiro\n"
    "L - Listar jardim\n"
    "H - Ajuda\n"
    "S - Sair\n";
}

void GestorComandos::mostrarAjuda() const {
    listarComandos();
}

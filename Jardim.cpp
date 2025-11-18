#include "Jardim.h"
#include "Ferramenta.h"
#include <ctime>
#include <cstdlib>
#include <vector>

Jardim::Jardim(int l, int c) : linhas(l), colunas(c) {
    grelha = new Posicao*[linhas];
    for (int i = 0; i < linhas; ++i) {
        grelha[i] = new Posicao[colunas];
    }
    inicializarSolo();
    colocarFerramentasIniciais();
}

Jardim::~Jardim() {
    if (grelha) {
        for (int i = 0; i < linhas; ++i) {
            delete[] grelha[i];
        }
        delete[] grelha;
    }
}

int Jardim::letraParaIndice(char letra) {
    if (letra >= 'a' && letra <= 'z')
        return letra - 'a';
    return -1;
}

bool Jardim::posicaoValida(char linha, char coluna) const {
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    return (l >= 0 && l < linhas && c >= 0 && c < colunas);
}

void Jardim::inicializarSolo() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            grelha[i][j].agua = 80 + std::rand() % 21;
            grelha[i][j].nutrientes = 40 + std::rand() % 11;
        }
    }
}

bool Jardim::posicaoVazia(char l, char c) const {
    int li = letraParaIndice(l);
    int co = letraParaIndice(c);
    if (li < 0 || co < 0 || li >= linhas || co >= colunas) return false;
    return (grelha[li][co].planta == nullptr && grelha[li][co].ferramenta == nullptr);
}

void Jardim::colocarFerramentasIniciais() {
    for (int k = 0; k < 3; ++k) {
        std::vector<std::pair<char, char>> vazias;
        for (int i = 0; i < linhas; ++i) {
            for (int j = 0; j < colunas; ++j) {
                char l = 'a' + i;
                char c = 'a' + j;
                if (posicaoVazia(l, c)) {
                    vazias.push_back({l, c});
                }
            }
        }
        if (vazias.empty()) break;
        int idx = std::rand() % vazias.size();
        char l = vazias[idx].first;
        char c = vazias[idx].second;
        int li = letraParaIndice(l);
        int co = letraParaIndice(c);
        grelha[li][co].ferramenta = Ferramenta::criarFerramentaAleatoria(proximoNumSerie++);
    }
}

Ferramenta* Jardim::removerFerramenta(char linha, char coluna) {
    if (!posicaoValida(linha, coluna)) return nullptr;
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    Ferramenta* f = grelha[l][c].ferramenta;
    grelha[l][c].ferramenta = nullptr;
    return f;
}

void Jardim::gerarNovaFerramentaAleatoria() {
    std::vector<std::pair<char, char>> vazias;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            char l = 'a' + i;
            char c = 'a' + j;
            if (posicaoVazia(l, c)) {
                vazias.push_back({l, c});
            }
        }
    }
    if (vazias.empty()) return;
    int idx = std::rand() % vazias.size();
    char l = vazias[idx].first;
    char c = vazias[idx].second;
    int li = letraParaIndice(l);
    int co = letraParaIndice(c);
    grelha[li][co].ferramenta = Ferramenta::criarFerramentaAleatoria(proximoNumSerie++);
}


void Jardim::mostrar() const {
    // Régua superior: A B C ...
    std::cout << "  ";
    for (int j = 0; j < colunas; ++j) {
        std::cout << static_cast<char>('A' + j) << " ";
    }
    std::cout << "\n";

    for (int i = 0; i < linhas; ++i) {
        std::cout << static_cast<char>('A' + i) << " ";
        for (int j = 0; j < colunas; ++j) {
            char simbolo = '.';

            if (jardineiro.estaDentro()) {
                char jL = jardineiro.getLinha();
                char jC = jardineiro.getColuna();
                int jI = letraParaIndice(jL);
                int jJ = letraParaIndice(jC);
                if (jI == i && jJ == j) {
                    simbolo = '*';
                } else if (grelha[i][j].planta != nullptr) {
                    simbolo = 'X'; // placeholder para Meta 1
                } else if (grelha[i][j].ferramenta != nullptr) {
                    simbolo = grelha[i][j].ferramenta->getTipo();
                }
            } else {
                if (grelha[i][j].planta != nullptr) {
                    simbolo = 'X';
                } else if (grelha[i][j].ferramenta != nullptr) {
                    simbolo = grelha[i][j].ferramenta->getTipo();
                }
            }

            std::cout << simbolo << " "; // ✅ ESPAÇO após cada símbolo
        }
        std::cout << "\n";
    }
}
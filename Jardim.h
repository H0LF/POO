#ifndef JARDIM_H
#define JARDIM_H

#include "Posicao.h"
#include "Jardineiro.h"
#include <iostream>
#include <cctype>

class Ferramenta;

class Jardim {
private:
    int linhas = 0;
    int colunas = 0;
    Posicao** grelha = nullptr;
    Jardineiro jardineiro;
    int proximoNumSerie = 1;

    void inicializarSolo();
    void colocarFerramentasIniciais();
    bool posicaoVazia(char l, char c) const;

public:
    Jardim() = default;
    Jardim(int l, int c);
    ~Jardim();

    static int letraParaIndice(char letra);
    bool posicaoValida(char linha, char coluna) const;

    int getLinhas() const { return linhas; }
    int getColunas() const { return colunas; }
    Jardineiro& getJardineiro() { return jardineiro; }

    Ferramenta* removerFerramenta(char linha, char coluna);
    void gerarNovaFerramentaAleatoria();

    void mostrar() const;
};

#endif // JARDIM_H
#ifndef JARDINEIRO_H
#define JARDINEIRO_H

class Ferramenta;

class Jardineiro {
private:
    bool dentro = false;
    char linha = 'a';
    char coluna = 'a';

public:
    Jardineiro() = default;
    ~Jardineiro() = default;

    void entrar(char l, char c) { dentro = true; linha = l; coluna = c; }
    void sair() { dentro = false; }
    bool estaDentro() const { return dentro; }
    char getLinha() const { return linha; }
    char getColuna() const { return coluna; }

    void adicionarFerramenta(Ferramenta* f);
};

#endif
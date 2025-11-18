#ifndef FERRAMENTA_H
#define FERRAMENTA_H

class Ferramenta {
private:
    char tipo;
    int numSerie;

public:
    Ferramenta(char t, int serie) : tipo(t), numSerie(serie) {}
    char getTipo() const { return tipo; }
    int getNumSerie() const { return numSerie; }

    static Ferramenta* criarFerramentaAleatoria(int serie);
};

#endif
#ifndef POSICAO_H
#define POSICAO_H

class Planta;
class Ferramenta;

class Posicao {
public:
    int agua = 0;
    int nutrientes = 0;
    Planta* planta = nullptr;
    Ferramenta* ferramenta = nullptr;

    Posicao() = default;
    ~Posicao() = default;
};

#endif
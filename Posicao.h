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
    
    // Rule of Five: classe não possui ownership dos ponteiros
    // O Jardim é responsável pela gestão da memória
    // Por isso usamos shallow copy e não apagamos no destructor
    Posicao(const Posicao&) = default;
    Posicao& operator=(const Posicao&) = default;
    Posicao(Posicao&&) = default;
    Posicao& operator=(Posicao&&) = default;
    ~Posicao() = default;
};

#endif
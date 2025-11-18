#include "Ferramenta.h"
#include <cstdlib>

Ferramenta* Ferramenta::criarFerramentaAleatoria(int serie) {
    char tipos[4] = {'g', 'a', 't', 'z'};
    char escolhido = tipos[rand() % 4];
    return new Ferramenta(escolhido, serie);
}
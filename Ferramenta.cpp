#include "Ferramenta.h"
#include "Jardim.h"
#include "Posicao.h"
#include "Planta.h"
#include "Settings.h"
#include <random>
#include <sstream>

// ========== CLASSE BASE ==========
Ferramenta* Ferramenta::criarFerramentaAleatoria(int serie) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(0, 3);
    
    int tipo = dist(gen);
    switch(tipo) {
        case 0: return new Regador(serie);
        case 1: return new Adubo(serie);
        case 2: return new Tesoura(serie);
        case 3: return new FerramentaZ(serie);
        default: return new Regador(serie);
    }
}

Ferramenta* Ferramenta::criarPorTipo(char tipo, int serie) {
    switch(tipo) {
        case 'g': case 'G': return new Regador(serie);
        case 'a': case 'A': return new Adubo(serie);
        case 't': case 'T': return new Tesoura(serie);
        case 'z': case 'Z': return new FerramentaZ(serie);
        default: return nullptr;
    }
}

// ========== REGADOR ==========
Regador::Regador(int serie) 
    : Ferramenta(serie), capacidade(Settings::Regador::capacidade) {}

void Regador::aplicar(Jardim& jardim, char linha, char coluna) {
    if (capacidade <= 0) return;
    
    Posicao* pos = jardim.getPosicao(linha, coluna);
    if (pos) {
        int dose = (capacidade >= Settings::Regador::dose) 
                    ? Settings::Regador::dose 
                    : capacidade;
        pos->agua += dose;
        capacidade -= dose;
    }
}

std::string Regador::getInfo() const {
    std::ostringstream oss;
    oss << "Regador #" << numSerie << " (Agua: " << capacidade << ")";
    return oss.str();
}

// ========== ADUBO ==========
Adubo::Adubo(int serie) 
    : Ferramenta(serie), capacidade(Settings::Adubo::capacidade) {}

void Adubo::aplicar(Jardim& jardim, char linha, char coluna) {
    if (capacidade <= 0) return;
    
    Posicao* pos = jardim.getPosicao(linha, coluna);
    if (pos) {
        int dose = (capacidade >= Settings::Adubo::dose) 
                    ? Settings::Adubo::dose 
                    : capacidade;
        pos->nutrientes += dose;
        capacidade -= dose;
    }
}

std::string Adubo::getInfo() const {
    std::ostringstream oss;
    oss << "Adubo #" << numSerie << " (Nutrientes: " << capacidade << ")";
    return oss.str();
}

// ========== TESOURA ==========
void Tesoura::aplicar(Jardim& jardim, char linha, char coluna) {
    Posicao* pos = jardim.getPosicao(linha, coluna);
    if (pos && pos->planta) {
        if (pos->planta->getBeleza() == "Feia") {
            int l = Jardim::letraParaIndice(linha);
            int c = Jardim::letraParaIndice(coluna);
            jardim.removerPlantaIdx(l, c);
        }
    }
}

std::string Tesoura::getInfo() const {
    std::ostringstream oss;
    oss << "Tesoura #" << numSerie << " (Infinita)";
    return oss.str();
}

// ========== VASSOURA MAGICA (Original - empurra plantas) ==========
FerramentaZ::FerramentaZ(int serie) 
    : Ferramenta(serie), usos(10) {}

void FerramentaZ::aplicar(Jardim& jardim, char linha, char coluna) {
    if (usos <= 0) return;
    
    int l = Jardim::letraParaIndice(linha);
    int c = Jardim::letraParaIndice(coluna);
    
    if (!jardim.posicaoValidaIdx(l, c)) return;
    
    Planta* planta = jardim.getPlantaIdx(l, c);
    if (planta) {
        // Empurra planta para posição vizinha aleatória vazia
        static std::random_device rd;
        static std::mt19937 gen(rd());
        
        int vizinhos[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        std::vector<int> vazias;
        
        for (int i = 0; i < 4; i++) {
            int nl = l + vizinhos[i][0];
            int nc = c + vizinhos[i][1];
            if (jardim.posicaoValidaIdx(nl, nc) && jardim.posicaoVaziaIdx(nl, nc)) {
                vazias.push_back(i);
            }
        }
        
        if (!vazias.empty()) {
            std::uniform_int_distribution<> dist(0, vazias.size() - 1);
            int idx = vazias[dist(gen)];
            int nl = l + vizinhos[idx][0];
            int nc = c + vizinhos[idx][1];
            
            // Move planta (sem apagar, só muda ponteiro)
            jardim.colocarPlantaIdx(nl, nc, planta);
            jardim.removerPlantaSemApagar(l, c);
            
            std::cout << "*** Vassoura empurrou " << planta->getNome() 
                      << " para (" << Jardim::indiceParaLetra(nl) 
                      << Jardim::indiceParaLetra(nc) << ")!\n";
            
            usos--;
        }
    }
}

std::string FerramentaZ::getInfo() const {
    std::ostringstream oss;
    oss << "Vassoura Magica #" << numSerie << " (Usos: " << usos << "/10)";
    return oss.str();
}
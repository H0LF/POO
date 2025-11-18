#include "Jardineiro.h"
#include "Ferramenta.h"
#include "Jardim.h"
#include <sstream>
#include <iostream>
#include <algorithm>
#include <utility>

Jardineiro::Jardineiro(const Jardineiro& outro)
    : dentro(outro.dentro), linha(outro.linha), coluna(outro.coluna) {
    // Deep copy das ferramentas
    for (const Ferramenta* f : outro.ferramentas) {
        ferramentas.push_back(f->clone());
    }
    // Deep copy da ferramenta na mão
    if (outro.ferramentaNaMao) {
        ferramentaNaMao = outro.ferramentaNaMao->clone();
    }
}

Jardineiro& Jardineiro::operator=(const Jardineiro& outro) {
    if (this != &outro) {
        // Limpar ferramentas antigas
        for (Ferramenta* f : ferramentas) {
            delete f;
        }
        ferramentas.clear();
        delete ferramentaNaMao;
        ferramentaNaMao = nullptr;
        
        // Copiar dados
        dentro = outro.dentro;
        linha = outro.linha;
        coluna = outro.coluna;
        
        // Deep copy das ferramentas
        for (const Ferramenta* f : outro.ferramentas) {
            ferramentas.push_back(f->clone());
        }
        if (outro.ferramentaNaMao) {
            ferramentaNaMao = outro.ferramentaNaMao->clone();
        }
    }
    return *this;
}

Jardineiro::Jardineiro(Jardineiro&& outro) noexcept
    : dentro(outro.dentro), linha(outro.linha), coluna(outro.coluna),
      ferramentas(std::move(outro.ferramentas)),
      ferramentaNaMao(outro.ferramentaNaMao) {
    outro.ferramentaNaMao = nullptr;
}

Jardineiro& Jardineiro::operator=(Jardineiro&& outro) noexcept {
    if (this != &outro) {
        // Limpar ferramentas antigas
        for (Ferramenta* f : ferramentas) {
            delete f;
        }
        delete ferramentaNaMao;
        
        // Move dados
        dentro = outro.dentro;
        linha = outro.linha;
        coluna = outro.coluna;
        ferramentas = std::move(outro.ferramentas);
        ferramentaNaMao = outro.ferramentaNaMao;
        outro.ferramentaNaMao = nullptr;
    }
    return *this;
}

Jardineiro::~Jardineiro() noexcept {
    for (Ferramenta* f : ferramentas) {
        delete f;
    }
    delete ferramentaNaMao;
}

void Jardineiro::adicionarFerramenta(Ferramenta* f) {
    if (f) {
        ferramentas.push_back(f);
        std::cout << "Apanhaste: " << f->getInfo() << "\n";
    }
}

bool Jardineiro::pegarFerramenta(int numSerie) {
    // Procurar ferramenta
    for (size_t i = 0; i < ferramentas.size(); ++i) {
        if (ferramentas[i]->getNumSerie() == numSerie) {
            // Se já tem uma na mão, guarda-a
            if (ferramentaNaMao) {
                ferramentas.push_back(ferramentaNaMao);
            }
            
            // Pega a nova
            ferramentaNaMao = ferramentas[i];
            
            // Otimização: swap com o último + pop_back (O(1) em vez de O(n))
            if (i != ferramentas.size() - 1) {
                std::swap(ferramentas[i], ferramentas.back());
            }
            ferramentas.pop_back();
            
            return true;
        }
    }
    
    return false;
}

bool Jardineiro::largarFerramenta() {
    if (ferramentaNaMao) {
        ferramentas.push_back(ferramentaNaMao);
        ferramentaNaMao = nullptr;
        return true;
    }
    return false;
}

bool Jardineiro::comprarFerramenta(char tipo, int& proximoNumSerie) {
    Ferramenta* nova = Ferramenta::criarPorTipo(tipo, proximoNumSerie);
    if (nova) {
        ferramentas.push_back(nova);
        proximoNumSerie++;
        return true;
    }
    return false;
}

void Jardineiro::aplicarFerramentaNaMao(Jardim& jardim) {
    if (ferramentaNaMao && dentro) {
        ferramentaNaMao->aplicar(jardim, linha, coluna);
        
        // Verificar se ficou gasta
        if (ferramentaNaMao->estaGasta()) {
            char tipo = ferramentaNaMao->getTipo();
            int serie = ferramentaNaMao->getNumSerie();
            
            // Mensagens criativas por tipo de ferramenta
            switch(tipo) {
                case 'g':
                    std::cout << "*** O Regador #" << serie << " secou completamente!\n";
                    std::cout << "    Frustrado, atirou-o tao longe que saiu do simulador!\n";
                    break;
                case 'a':
                    std::cout << "*** O Adubo #" << serie << " acabou!\n";
                    std::cout << "    O saco vazio foi levado pelo vento para o quintal do vizinho...\n";
                    break;
                case 'z':
                    std::cout << "*** A Vassoura Magica #" << serie << " perdeu a magia!\n";
                    std::cout << "    As cerdas caíram todas e agora e apenas um cabo inutil...\n";
                    break;
                default:
                    std::cout << "*** A ferramenta #" << serie << " ficou gasta!\n";
            }
            
            delete ferramentaNaMao;
            ferramentaNaMao = nullptr;
        }
    }
}

void Jardineiro::removerFerramentasGastas() {
    // Usar erase-remove idiom
    ferramentas.erase(
        std::remove_if(ferramentas.begin(), ferramentas.end(),
            [](Ferramenta* f) {
                if (f->estaGasta()) {
                    delete f;
                    return true;
                }
                return false;
            }),
        ferramentas.end()
    );
}

std::string Jardineiro::listarFerramentas() const {
    std::ostringstream oss;
    
    if (ferramentaNaMao) {
        oss << "[NA MAO] " << ferramentaNaMao->getInfo() << "\n";
    }
    
    if (ferramentas.empty() && !ferramentaNaMao) {
        oss << "Nenhuma ferramenta.\n";
    } else {
        for (const Ferramenta* f : ferramentas) {
            oss << "  " << f->getInfo() << "\n";
        }
    }
    
    return oss.str();
}
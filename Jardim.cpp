#include "Jardim.h"
#include "Ferramenta.h"
#include "Planta.h"
#include "Settings.h"
#include <random>
#include <vector>
#include <sstream>
#include <iomanip>

Jardim::Jardim(int l, int c) : linhas(l), colunas(c) {
    grelha = new Posicao*[linhas];
    for (int i = 0; i < linhas; ++i) {
        grelha[i] = new Posicao[colunas];
    }
    inicializarSolo();
    colocarFerramentasIniciais();
    resetarContadores();
}

Jardim::Jardim(const Jardim& outro) 
    : linhas(outro.linhas), colunas(outro.colunas),
      jardineiro(outro.jardineiro),
      proximoNumSerie(outro.proximoNumSerie),
      instanteAtual(outro.instanteAtual),
      movimentosRestantes(outro.movimentosRestantes),
      plantacoesRestantes(outro.plantacoesRestantes),
      colheitasRestantes(outro.colheitasRestantes),
      entradasSaidasRestantes(outro.entradasSaidasRestantes) {
    
    // Deep copy da grelha
    grelha = new Posicao*[linhas];
    for (int i = 0; i < linhas; ++i) {
        grelha[i] = new Posicao[colunas];
        for (int j = 0; j < colunas; ++j) {
            grelha[i][j].agua = outro.grelha[i][j].agua;
            grelha[i][j].nutrientes = outro.grelha[i][j].nutrientes;
            
            // Deep copy de plantas usando clone()
            if (outro.grelha[i][j].planta) {
                grelha[i][j].planta = outro.grelha[i][j].planta->clone();
            }
            
            // Deep copy de ferramentas usando clone()
            if (outro.grelha[i][j].ferramenta) {
                grelha[i][j].ferramenta = outro.grelha[i][j].ferramenta->clone();
            }
        }
    }
}

Jardim& Jardim::operator=(const Jardim& outro) {
    if (this != &outro) {
        // Destruir recursos antigos
        if (grelha) {
            for (int i = 0; i < linhas; ++i) {
                for (int j = 0; j < colunas; ++j) {
                    delete grelha[i][j].planta;
                    delete grelha[i][j].ferramenta;
                }
                delete[] grelha[i];
            }
            delete[] grelha;
        }
        
        // Copiar usando copy constructor
        linhas = outro.linhas;
        colunas = outro.colunas;
        jardineiro = outro.jardineiro;
        proximoNumSerie = outro.proximoNumSerie;
        instanteAtual = outro.instanteAtual;
        movimentosRestantes = outro.movimentosRestantes;
        plantacoesRestantes = outro.plantacoesRestantes;
        colheitasRestantes = outro.colheitasRestantes;
        entradasSaidasRestantes = outro.entradasSaidasRestantes;
        
        // Deep copy da grelha
        grelha = new Posicao*[linhas];
        for (int i = 0; i < linhas; ++i) {
            grelha[i] = new Posicao[colunas];
            for (int j = 0; j < colunas; ++j) {
                grelha[i][j].agua = outro.grelha[i][j].agua;
                grelha[i][j].nutrientes = outro.grelha[i][j].nutrientes;
                if (outro.grelha[i][j].planta) {
                    grelha[i][j].planta = outro.grelha[i][j].planta->clone();
                }
                if (outro.grelha[i][j].ferramenta) {
                    grelha[i][j].ferramenta = outro.grelha[i][j].ferramenta->clone();
                }
            }
        }
    }
    return *this;
}

Jardim::Jardim(Jardim&& outro) noexcept
    : linhas(outro.linhas), colunas(outro.colunas),
      grelha(outro.grelha),
      jardineiro(std::move(outro.jardineiro)),
      proximoNumSerie(outro.proximoNumSerie),
      instanteAtual(outro.instanteAtual),
      movimentosRestantes(outro.movimentosRestantes),
      plantacoesRestantes(outro.plantacoesRestantes),
      colheitasRestantes(outro.colheitasRestantes),
      entradasSaidasRestantes(outro.entradasSaidasRestantes) {
    outro.grelha = nullptr;
    outro.linhas = 0;
    outro.colunas = 0;
}

Jardim& Jardim::operator=(Jardim&& outro) noexcept {
    if (this != &outro) {
        // Destruir recursos antigos
        if (grelha) {
            for (int i = 0; i < linhas; ++i) {
                for (int j = 0; j < colunas; ++j) {
                    delete grelha[i][j].planta;
                    delete grelha[i][j].ferramenta;
                }
                delete[] grelha[i];
            }
            delete[] grelha;
        }
        
        // Move dados
        linhas = outro.linhas;
        colunas = outro.colunas;
        grelha = outro.grelha;
        jardineiro = std::move(outro.jardineiro);
        proximoNumSerie = outro.proximoNumSerie;
        instanteAtual = outro.instanteAtual;
        movimentosRestantes = outro.movimentosRestantes;
        plantacoesRestantes = outro.plantacoesRestantes;
        colheitasRestantes = outro.colheitasRestantes;
        entradasSaidasRestantes = outro.entradasSaidasRestantes;
        
        outro.grelha = nullptr;
        outro.linhas = 0;
        outro.colunas = 0;
    }
    return *this;
}
//destructor
Jardim::~Jardim() noexcept {
    if (grelha) {
        for (int i = 0; i < linhas; ++i) {
            for (int j = 0; j < colunas; ++j) {
                delete grelha[i][j].planta;
                delete grelha[i][j].ferramenta;
            }
            delete[] grelha[i];
        }
        delete[] grelha;
    }
}

int Jardim::letraParaIndice(char letra) {
    if (letra >= 'a' && letra <= 'z')
        return letra - 'a';
    if (letra >= 'A' && letra <= 'Z')
        return letra - 'A';
    return -1;
}

char Jardim::indiceParaLetra(int idx) {
    if (idx >= 0 && idx < 26)
        return 'a' + idx;
    return '?';
}

bool Jardim::posicaoValida(char linha, char coluna) const {
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    return (l >= 0 && l < linhas && c >= 0 && c < colunas);
}

bool Jardim::posicaoValidaIdx(int linha, int coluna) const {
    return (linha >= 0 && linha < linhas && coluna >= 0 && coluna < colunas);
}

bool Jardim::posicaoVaziaIdx(int linha, int coluna) const {
    if (!posicaoValidaIdx(linha, coluna)) return false;
    return grelha[linha][coluna].planta == nullptr;
}

void Jardim::inicializarSolo() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
    std::uniform_int_distribution<> distAgua(Settings::Jardim::agua_min, Settings::Jardim::agua_max);
    std::uniform_int_distribution<> distNut(Settings::Jardim::nutrientes_min, Settings::Jardim::nutrientes_max);
    
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            grelha[i][j].agua = distAgua(gen);
            grelha[i][j].nutrientes = distNut(gen);
        }
    }
}

void Jardim::resetarContadores() {
    movimentosRestantes = Settings::Jardineiro::max_movimentos;
    plantacoesRestantes = Settings::Jardineiro::max_plantacoes;
    colheitasRestantes = Settings::Jardineiro::max_colheitas;
    entradasSaidasRestantes = Settings::Jardineiro::max_entradas_saidas;
}

bool Jardim::posicaoVazia(char l, char c) const {
    int li = letraParaIndice(l);
    int co = letraParaIndice(c);
    if (li < 0 || co < 0 || li >= linhas || co >= colunas) return false;
    return (grelha[li][co].planta == nullptr && grelha[li][co].ferramenta == nullptr);
}

void Jardim::colocarFerramentasIniciais() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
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
        
        std::uniform_int_distribution<> dist(0, vazias.size() - 1);
        int idx = dist(gen);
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
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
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
    
    std::uniform_int_distribution<> dist(0, vazias.size() - 1);
    int idx = dist(gen);
    char l = vazias[idx].first;
    char c = vazias[idx].second;
    int li = letraParaIndice(l);
    int co = letraParaIndice(c);
    grelha[li][co].ferramenta = Ferramenta::criarFerramentaAleatoria(proximoNumSerie++);
}


// ========== GETTERS ==========
Posicao* Jardim::getPosicao(char linha, char coluna) {
    if (!posicaoValida(linha, coluna)) return nullptr;
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    return &grelha[l][c];
}

Posicao* Jardim::getPosicaoIdx(int linha, int coluna) {
    if (!posicaoValidaIdx(linha, coluna)) return nullptr;
    return &grelha[linha][coluna];
}

Planta* Jardim::getPlantaIdx(int linha, int coluna) {
    if (!posicaoValidaIdx(linha, coluna)) return nullptr;
    return grelha[linha][coluna].planta;
}

// ========== PLANTAS ==========
bool Jardim::plantarPlanta(char linha, char coluna, char tipo) {
    if (!posicaoValida(linha, coluna)) return false;
    if (plantacoesRestantes <= 0) return false;
    
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    
    if (grelha[l][c].planta != nullptr) return false;
    
    Planta* nova = nullptr;
    switch(tipo) {
        case 'c': case 'C': nova = new Cacto(); break;
        case 'r': case 'R': nova = new Roseira(); break;
        case 'e': case 'E': nova = new ErvaDaninha(); break;
        case 'x': case 'X': nova = new Exotica(); break;
        default: return false;
    }
    
    grelha[l][c].planta = nova;
    plantacoesRestantes--;
    return true;
}

bool Jardim::colherPlanta(char linha, char coluna) {
    if (!posicaoValida(linha, coluna)) return false;
    if (colheitasRestantes <= 0) return false;
    
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    
    if (grelha[l][c].planta == nullptr) return false;
    
    delete grelha[l][c].planta;
    grelha[l][c].planta = nullptr;
    colheitasRestantes--;
    return true;
}

void Jardim::colocarPlantaIdx(int linha, int coluna, Planta* p) {
    if (!posicaoValidaIdx(linha, coluna)) {
        delete p;
        return;
    }
    delete grelha[linha][coluna].planta;
    grelha[linha][coluna].planta = p;
}

void Jardim::removerPlantaIdx(int linha, int coluna) {
    if (!posicaoValidaIdx(linha, coluna)) return;
    delete grelha[linha][coluna].planta;
    grelha[linha][coluna].planta = nullptr;
}

void Jardim::removerPlantaSemApagar(int linha, int coluna) {
    if (!posicaoValidaIdx(linha, coluna)) return;
    grelha[linha][coluna].planta = nullptr;
}

std::vector<std::pair<int, int>> Jardim::getPosicoesComPlantas() const {
    std::vector<std::pair<int, int>> resultado;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            if (grelha[i][j].planta != nullptr) {
                resultado.push_back({i, j});
            }
        }
    }
    return resultado;
}

// ========== MOVIMENTO DO JARDINEIRO ==========
bool Jardim::moverJardineiro(char direcao) {
    if (!jardineiro.estaDentro()) return false;
    if (movimentosRestantes <= 0) return false;
    
    int l = letraParaIndice(jardineiro.getLinha());
    int c = letraParaIndice(jardineiro.getColuna());
    
    switch(direcao) {
        case 'c': case 'C': l--; break; // cima
        case 'b': case 'B': l++; break; // baixo
        case 'e': case 'E': c--; break; // esquerda
        case 'd': case 'D': c++; break; // direita
        default: return false;
    }
    
    if (!posicaoValidaIdx(l, c)) return false;
    
    jardineiro.moverPara(indiceParaLetra(l), indiceParaLetra(c));
    movimentosRestantes--;
    
    // Apanhar ferramenta se existir
    if (grelha[l][c].ferramenta != nullptr) {
        jardineiro.adicionarFerramenta(grelha[l][c].ferramenta);
        grelha[l][c].ferramenta = nullptr;
        gerarNovaFerramentaAleatoria();
    }
    
    return true;
}

bool Jardim::jardineiroPodeEntrar() const {
    return entradasSaidasRestantes > 0;
}

bool Jardim::jardineiroPodeSair() const {
    return entradasSaidasRestantes > 0;
}

bool Jardim::jardineiroPodeMover() const {
    return movimentosRestantes > 0;
}

bool Jardim::jardineiroPodePlantar() const {
    return plantacoesRestantes > 0;
}

bool Jardim::jardineiroPodeColher() const {
    return colheitasRestantes > 0;
}

// ========== SIMULAÇÃO ==========
void Jardim::avancarInstante() {
    instanteAtual++;
    resetarContadores();
    
    std::cout << "\n=== Instante " << instanteAtual << " ===\n";
    
    // Coletar posições com plantas ANTES de iterar
    auto posicoes = getPosicoesComPlantas();
    
    // Atualizar plantas
    for (const auto& pos : posicoes) {
        int i = pos.first;
        int j = pos.second;
        
        if (grelha[i][j].planta != nullptr) {
            grelha[i][j].planta->atualizarInstante(grelha[i][j], *this, i, j);
            
            // Verificar se deve morrer
            if (grelha[i][j].planta->deveMorrer()) {
                std::cout << "Planta " << grelha[i][j].planta->getNome() 
                          << " morreu em (" << indiceParaLetra(i) << indiceParaLetra(j) << ")\n";
                grelha[i][j].planta->aoMorrer(grelha[i][j]);
                delete grelha[i][j].planta;
                grelha[i][j].planta = nullptr;
            }
        }
    }
    
    // Aplicar ferramenta na mão do jardineiro
    if (jardineiro.estaDentro()) {
        jardineiro.aplicarFerramentaNaMao(*this);
    }
}

// ========== VISUALIZAÇÃO ==========
void Jardim::mostrar() const {
    // Header com letras das colunas
    std::cout << "\n   ";
    for (int j = 0; j < colunas; ++j) {
        std::cout << " " << static_cast<char>('A' + j) << "  ";
    }
    std::cout << "\n";
    
    // Linha superior
    std::cout << "  +";
    for (int j = 0; j < colunas; ++j) {
        std::cout << "---+";
    }
    std::cout << "\n";

    // Conteúdo do jardim
    for (int i = 0; i < linhas; ++i) {
        std::cout << static_cast<char>('A' + i) << " |";
        
        for (int j = 0; j < colunas; ++j) {
            char simbolo = ' ';

            bool mostrarJardineiro = false;
            if (jardineiro.estaDentro()) {
                int jI = letraParaIndice(jardineiro.getLinha());
                int jJ = letraParaIndice(jardineiro.getColuna());
                if (jI == i && jJ == j) {
                    mostrarJardineiro = true;
                }
            }
            
            if (mostrarJardineiro) {
                simbolo = '*';
            } else if (grelha[i][j].planta != nullptr) {
                simbolo = grelha[i][j].planta->getTipo();
            } else if (grelha[i][j].ferramenta != nullptr) {
                simbolo = grelha[i][j].ferramenta->getTipo();
            }

            std::cout << " " << simbolo << " |";
        }
        std::cout << " " << static_cast<char>('A' + i) << "\n";
        
        // Linha separadora
        std::cout << "  +";
        for (int j = 0; j < colunas; ++j) {
            std::cout << "---+";
        }
        std::cout << "\n";
    }
    
    // Footer com letras das colunas
    std::cout << "   ";
    for (int j = 0; j < colunas; ++j) {
        std::cout << " " << static_cast<char>('A' + j) << "  ";
    }
    std::cout << "\n";
}

std::string Jardim::getInfoPosicao(char linha, char coluna) const {
    if (!posicaoValida(linha, coluna)) return "Posicao invalida";
    
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    
    std::ostringstream oss;
    oss << "Posicao (" << linha << coluna << "):\n";
    oss << "  Agua: " << grelha[l][c].agua << "\n";
    oss << "  Nutrientes: " << grelha[l][c].nutrientes << "\n";
    
    if (grelha[l][c].planta) {
        oss << "  Planta: " << grelha[l][c].planta->getInfo() << "\n";
    }
    if (grelha[l][c].ferramenta) {
        oss << "  Ferramenta: " << grelha[l][c].ferramenta->getTipo() 
            << " #" << grelha[l][c].ferramenta->getNumSerie() << "\n";
    }
    
    return oss.str();
}

std::string Jardim::getInfoPlanta(char linha, char coluna) const {
    if (!posicaoValida(linha, coluna)) return "Posicao invalida";
    
    int l = letraParaIndice(linha);
    int c = letraParaIndice(coluna);
    
    if (grelha[l][c].planta == nullptr) {
        return "Nao ha planta nesta posicao";
    }
    
    return grelha[l][c].planta->getInfo();
}

void Jardim::listarPlantas() const {
    std::cout << "\n=== Plantas no Jardim ===\n";
    bool encontrou = false;
    
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            if (grelha[i][j].planta != nullptr) {
                encontrou = true;
                std::cout << "(" << indiceParaLetra(i) << indiceParaLetra(j) << ") ";
                std::cout << grelha[i][j].planta->getInfo() << "\n";
                std::cout << "  Solo - Agua: " << grelha[i][j].agua 
                          << " | Nutrientes: " << grelha[i][j].nutrientes << "\n";
            }
        }
    }
    
    if (!encontrou) {
        std::cout << "Nenhuma planta no jardim.\n";
    }
}

void Jardim::listarArea() const {
    std::cout << "\n=== Area do Jardim ===\n";
    bool encontrou = false;
    
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            if (grelha[i][j].planta != nullptr || grelha[i][j].ferramenta != nullptr) {
                encontrou = true;
                std::cout << "(" << indiceParaLetra(i) << indiceParaLetra(j) << "): ";
                std::cout << "Agua=" << grelha[i][j].agua 
                          << " Nut=" << grelha[i][j].nutrientes;
                
                if (grelha[i][j].planta) {
                    std::cout << " | " << grelha[i][j].planta->getNome();
                }
                if (grelha[i][j].ferramenta) {
                    std::cout << " | Ferr:" << grelha[i][j].ferramenta->getTipo();
                }
                std::cout << "\n";
            }
        }
    }
    
    if (!encontrou) {
        std::cout << "Area vazia.\n";
    }
}
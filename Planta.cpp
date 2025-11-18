#include "Planta.h"
#include "Posicao.h"
#include "Jardim.h"
#include "Settings.h"
#include <sstream>

// ========== CLASSE BASE PLANTA ==========
Planta::Planta(int agua, int nutrientes) 
    : aguaAcumulada(agua), nutrientesAcumulados(nutrientes), instantes(0) {}

std::string Planta::getInfo() const {
    std::ostringstream oss;
    oss << getNome() << " | Agua: " << aguaAcumulada 
        << " | Nutrientes: " << nutrientesAcumulados 
        << " | Instantes: " << instantes;
    return oss.str();
}

// ========== CACTO ==========
Cacto::Cacto() 
    : Planta(0, 0), 
      instantesAguaAlta(0), 
      instantesNutrientesBaixos(0),
      nutrientesAbsorvidos(0) {}

void Cacto::atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) {
    instantes++;
    
    // Absorve 25% da água do solo
    int aguaAbsorvida = solo.agua * Settings::Cacto::absorcao_agua_percentagem / 100;
    aguaAcumulada += aguaAbsorvida;
    solo.agua -= aguaAbsorvida;
    
    // Absorve até 5 nutrientes do solo
    int nutAbs = (solo.nutrientes >= Settings::Cacto::absorcao_nutrientes) 
                  ? Settings::Cacto::absorcao_nutrientes 
                  : solo.nutrientes;
    nutrientesAcumulados += nutAbs;
    nutrientesAbsorvidos += nutAbs;
    solo.nutrientes -= nutAbs;
    
    // Verifica condições de morte
    if (solo.agua > Settings::Cacto::morre_agua_solo_maior) {
        instantesAguaAlta++;
    } else {
        instantesAguaAlta = 0;
    }
    
    if (solo.nutrientes < Settings::Cacto::morre_nutrientes_solo_menor) {
        instantesNutrientesBaixos++;
    } else {
        instantesNutrientesBaixos = 0;
    }
    
    // Multiplicação
    if (nutrientesAcumulados > Settings::Cacto::multiplica_nutrientes_maior && 
        aguaAcumulada > Settings::Cacto::multiplica_agua_maior) {
        
        // Procurar posição vizinha vazia
        int vizinhos[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        for (int i = 0; i < 4; i++) {
            int nl = linha + vizinhos[i][0];
            int nc = coluna + vizinhos[i][1];
            
            if (jardim.posicaoValidaIdx(nl, nc) && jardim.posicaoVaziaIdx(nl, nc)) {
                Cacto* nova = new Cacto();
                nova->aguaAcumulada = aguaAcumulada / 2;
                nova->nutrientesAcumulados = nutrientesAcumulados / 2;
                
                jardim.colocarPlantaIdx(nl, nc, nova);
                
                aguaAcumulada /= 2;
                nutrientesAcumulados /= 2;
                break;
            }
        }
    }
}

bool Cacto::deveMorrer() const {
    return (instantesAguaAlta >= Settings::Cacto::morre_agua_solo_instantes) ||
           (instantesNutrientesBaixos > Settings::Cacto::morre_nutrientes_solo_instantes);
}

void Cacto::aoMorrer(Posicao& solo) {
    solo.nutrientes += nutrientesAbsorvidos;
}

// ========== ROSEIRA ==========
Roseira::Roseira() 
    : Planta(Settings::Roseira::inicial_agua, Settings::Roseira::inicial_nutrientes),
      aguaAbsorvida(0),
      nutrientesAbsorvidos(0),
      rodeadaPorPlantas(false) {}

void Roseira::atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) {
    instantes++;
    
    // Perde água e nutrientes
    aguaAcumulada -= Settings::Roseira::perda_agua;
    nutrientesAcumulados -= Settings::Roseira::perda_nutrientes;
    
    // Absorve do solo
    int aguaAbs = (solo.agua >= Settings::Roseira::absorcao_agua) 
                   ? Settings::Roseira::absorcao_agua 
                   : solo.agua;
    aguaAcumulada += aguaAbs;
    aguaAbsorvida += aguaAbs;
    solo.agua -= aguaAbs;
    
    int nutAbs = (solo.nutrientes >= Settings::Roseira::absorcao_nutrientes) 
                  ? Settings::Roseira::absorcao_nutrientes 
                  : solo.nutrientes;
    nutrientesAcumulados += nutAbs;
    nutrientesAbsorvidos += nutAbs;
    solo.nutrientes -= nutAbs;
    
    // Verifica se está rodeada (morte)
    int vizinhos[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
    bool todosOcupados = true;
    for (int i = 0; i < 4; i++) {
        int nl = linha + vizinhos[i][0];
        int nc = coluna + vizinhos[i][1];
        if (!jardim.posicaoValidaIdx(nl, nc) || jardim.posicaoVaziaIdx(nl, nc)) {
            todosOcupados = false;
            break;
        }
    }
    if (todosOcupados) {
        rodeadaPorPlantas = true;
    }
    
    // Multiplicação
    if (nutrientesAcumulados > Settings::Roseira::multiplica_nutrientes_maior) {
        for (int i = 0; i < 4; i++) {
            int nl = linha + vizinhos[i][0];
            int nc = coluna + vizinhos[i][1];
            
            if (jardim.posicaoValidaIdx(nl, nc) && jardim.posicaoVaziaIdx(nl, nc)) {
                Roseira* nova = new Roseira();
                nova->aguaAcumulada = aguaAcumulada * Settings::Roseira::nova_agua_percentagem / 100;
                nova->nutrientesAcumulados = Settings::Roseira::nova_nutrientes;
                
                jardim.colocarPlantaIdx(nl, nc, nova);
                
                aguaAcumulada = aguaAcumulada * Settings::Roseira::original_agua_percentagem / 100;
                nutrientesAcumulados = Settings::Roseira::original_nutrientes;
                break;
            }
        }
    }
}

bool Roseira::deveMorrer() const {
    if (aguaAcumulada < Settings::Roseira::morre_agua_menor) return true;
    if (nutrientesAcumulados < Settings::Roseira::morre_nutrientes_menor) return true;
    if (nutrientesAcumulados > Settings::Roseira::morre_nutrientes_maior) return true;
    if (rodeadaPorPlantas) return true;
    return false;
}

void Roseira::aoMorrer(Posicao& solo) {
    solo.nutrientes += nutrientesAbsorvidos / 2;
    solo.agua += aguaAbsorvida / 2;
}

// ========== ERVA DANINHA ==========
ErvaDaninha::ErvaDaninha() 
    : Planta(Settings::ErvaDaninha::inicial_agua, Settings::ErvaDaninha::inicial_nutrientes),
      instantesDesdeMultiplicacao(0) {}

void ErvaDaninha::atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) {
    instantes++;
    instantesDesdeMultiplicacao++;
    
    // Absorve do solo
    int aguaAbs = (solo.agua >= Settings::ErvaDaninha::absorcao_agua) 
                   ? Settings::ErvaDaninha::absorcao_agua 
                   : solo.agua;
    aguaAcumulada += aguaAbs;
    solo.agua -= aguaAbs;
    
    int nutAbs = (solo.nutrientes >= Settings::ErvaDaninha::absorcao_nutrientes) 
                  ? Settings::ErvaDaninha::absorcao_nutrientes 
                  : solo.nutrientes;
    nutrientesAcumulados += nutAbs;
    solo.nutrientes -= nutAbs;
    
    // Multiplicação (mata planta vizinha)
    if (nutrientesAcumulados > Settings::ErvaDaninha::multiplica_nutrientes_maior && 
        instantesDesdeMultiplicacao >= Settings::ErvaDaninha::multiplica_instantes) {
        
        int vizinhos[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        for (int i = 0; i < 4; i++) {
            int nl = linha + vizinhos[i][0];
            int nc = coluna + vizinhos[i][1];
            
            if (jardim.posicaoValidaIdx(nl, nc)) {
                // Cria nova erva daninha (mata o que lá estiver)
                ErvaDaninha* nova = new ErvaDaninha();
                jardim.colocarPlantaIdx(nl, nc, nova); // substitui qualquer planta
                instantesDesdeMultiplicacao = 0;
                break;
            }
        }
    }
}

bool ErvaDaninha::deveMorrer() const {
    return instantes >= Settings::ErvaDaninha::morre_instantes;
}

void ErvaDaninha::aoMorrer(Posicao& /* solo */) {
    // Não deixa nada no solo
}

// ========== PLANTA CARNÍVORA (Original - devora vizinhos) ==========
Exotica::Exotica() 
    : Planta(30, 40), instantesSemComer(0), plantasComidas(0) {}

void Exotica::atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) {
    instantes++;
    instantesSemComer++;
    
    // Perde energia (água e nutrientes) a cada instante
    aguaAcumulada -= 2;
    nutrientesAcumulados -= 3;
    
    // Absorve do solo (pouco, é carnívora)
    int aguaAbs = (solo.agua >= 3) ? 3 : solo.agua;
    aguaAcumulada += aguaAbs;
    solo.agua -= aguaAbs;
    
    // Tenta comer planta vizinha a cada 5 instantes
    if (instantesSemComer >= 5) {
        int vizinhos[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        
        for (int i = 0; i < 4; i++) {
            int nl = linha + vizinhos[i][0];
            int nc = coluna + vizinhos[i][1];
            
            if (jardim.posicaoValidaIdx(nl, nc)) {
                Planta* vizinho = jardim.getPlantaIdx(nl, nc);
                if (vizinho && vizinho->getTipo() != 'x') {
                    // Come a planta vizinha!
                    aguaAcumulada += vizinho->getAgua();
                    nutrientesAcumulados += vizinho->getNutrientes();
                    jardim.removerPlantaIdx(nl, nc);
                    instantesSemComer = 0;
                    plantasComidas++;
                    break;
                }
            }
        }
    }
    
    // Multiplica-se após comer 3 plantas
    if (plantasComidas >= 3 && nutrientesAcumulados > 80) {
        int vizinhos[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        for (int i = 0; i < 4; i++) {
            int nl = linha + vizinhos[i][0];
            int nc = coluna + vizinhos[i][1];
            
            if (jardim.posicaoValidaIdx(nl, nc) && jardim.posicaoVaziaIdx(nl, nc)) {
                Exotica* nova = new Exotica();
                nova->aguaAcumulada = aguaAcumulada / 3;
                nova->nutrientesAcumulados = nutrientesAcumulados / 3;
                jardim.colocarPlantaIdx(nl, nc, nova);
                
                aguaAcumulada = aguaAcumulada * 2 / 3;
                nutrientesAcumulados = nutrientesAcumulados * 2 / 3;
                plantasComidas = 0;
                break;
            }
        }
    }
}

bool Exotica::deveMorrer() const {
    return (aguaAcumulada <= 0 || nutrientesAcumulados <= 0 || instantesSemComer > 20);
}

void Exotica::aoMorrer(Posicao& solo) {
    // Planta carnívora morta deixa carne podre (muitos nutrientes)
    solo.nutrientes += nutrientesAcumulados / 2;
    solo.agua += aguaAcumulada / 2;
}

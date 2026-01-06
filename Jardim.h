#ifndef JARDIM_H
#define JARDIM_H

#include "Posicao.h"
#include "Jardineiro.h"
#include <iostream>
#include <cctype>
#include <map>
#include <string>
#include <vector>

class Ferramenta;
class Planta;

class Jardim {
private:
    int linhas = 0;
    int colunas = 0;
    Posicao** grelha = nullptr;// matriz 2D de posições
    Jardineiro jardineiro;
    int proximoNumSerie = 1;
    int instanteAtual = 0;
    
    // Contadores por turno
    int movimentosRestantes = 0;
    int plantacoesRestantes = 0;
    int colheitasRestantes = 0;
    int entradasSaidasRestantes = 0;

    void inicializarSolo();
    void colocarFerramentasIniciais();
    void resetarContadores();

public:
    Jardim() = default;
    Jardim(int l, int c);
    Jardim(const Jardim& outro);
    Jardim& operator=(const Jardim& outro);
    Jardim(Jardim&& outro) noexcept;
    Jardim& operator=(Jardim&& outro) noexcept;
    ~Jardim() noexcept;

    // Conversão de coordenadas
    static int letraParaIndice(char letra);
    static char indiceParaLetra(int idx);
    
    // Validação de posições
    bool posicaoValida(char linha, char coluna) const;
    bool posicaoValidaIdx(int linha, int coluna) const;
    bool posicaoVazia(char linha, char coluna) const;
    bool posicaoVaziaIdx(int linha, int coluna) const;

    // Getters
    int getLinhas() const { return linhas; }
    int getColunas() const { return colunas; }
    int getInstante() const { return instanteAtual; }
    Jardineiro& getJardineiro() { return jardineiro; }
    Posicao* getPosicao(char linha, char coluna);
    Posicao* getPosicaoIdx(int linha, int coluna);
    Planta* getPlantaIdx(int linha, int coluna);
    
    // Ferramentas
    Ferramenta* removerFerramenta(char linha, char coluna);
    void gerarNovaFerramentaAleatoria();
    int getProximoNumSerie() { return proximoNumSerie++; }

    // Plantas
    bool plantarPlanta(char linha, char coluna, char tipo);
    bool colherPlanta(char linha, char coluna);
    void colocarPlantaIdx(int linha, int coluna, Planta* p);
    void removerPlantaIdx(int linha, int coluna);
    void removerPlantaSemApagar(int linha, int coluna);
    std::vector<std::pair<int, int>> getPosicoesComPlantas() const;
    
    // Movimento do jardineiro
    bool moverJardineiro(char direcao);
    bool jardineiroPodeEntrar() const;
    bool jardineiroPodeSair() const;
    bool jardineiroPodeMover() const;
    bool jardineiroPodePlantar() const;
    bool jardineiroPodeColher() const;
    void decrementarEntradasSaidas() { entradasSaidasRestantes--; }
    
    // Simulação
    void avancarInstante();
    
    // Visualização
    void mostrar() const;
    std::string getInfoPosicao(char linha, char coluna) const;
    std::string getInfoPlanta(char linha, char coluna) const;
    void listarPlantas() const;
    void listarArea() const;
};

#endif // JARDIM_H
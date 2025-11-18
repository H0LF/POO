#ifndef JARDINEIRO_H
#define JARDINEIRO_H

#include <vector>
#include <string>

class Ferramenta;
class Jardim;

class Jardineiro {
private:
    bool dentro = false;
    char linha = 'a';
    char coluna = 'a';
    
    std::vector<Ferramenta*> ferramentas;
    Ferramenta* ferramentaNaMao = nullptr;

public:
    Jardineiro() = default;
    Jardineiro(const Jardineiro& outro);
    Jardineiro& operator=(const Jardineiro& outro);
    Jardineiro(Jardineiro&& outro) noexcept;
    Jardineiro& operator=(Jardineiro&& outro) noexcept;
    ~Jardineiro() noexcept;

    // Movimento
    void entrar(char l, char c) { dentro = true; linha = l; coluna = c; }
    void sair() { dentro = false; }
    void moverPara(char l, char c) { linha = l; coluna = c; }
    bool estaDentro() const { return dentro; }
    char getLinha() const { return linha; }
    char getColuna() const { return coluna; }

    // Gestão de ferramentas
    void adicionarFerramenta(Ferramenta* f);
    bool pegarFerramenta(int numSerie);
    bool largarFerramenta();
    bool comprarFerramenta(char tipo, int& proximoNumSerie);
    void aplicarFerramentaNaMao(Jardim& jardim);
    void removerFerramentasGastas();
    
    // Info
    std::string listarFerramentas() const;
    Ferramenta* getFerramentaNaMao() const { return ferramentaNaMao; }
    const std::vector<Ferramenta*>& getFerramentas() const { return ferramentas; }
};

#endif
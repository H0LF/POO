#ifndef FERRAMENTA_H
#define FERRAMENTA_H

#include <string>

class Jardim;
class Posicao;

// Classe base abstrata
class Ferramenta {
protected:
    int numSerie;

public:
    Ferramenta(int serie) : numSerie(serie) {}
    virtual ~Ferramenta() = default;

    // Métodos virtuais puros
    virtual char getTipo() const = 0;
    virtual std::string getNome() const = 0;
    virtual void aplicar(Jardim& jardim, char linha, char coluna) = 0;
    virtual bool estaGasta() const = 0;
    virtual std::string getInfo() const = 0;
    virtual Ferramenta* clone() const = 0;
    
    int getNumSerie() const { return numSerie; }
    
    static Ferramenta* criarFerramentaAleatoria(int serie);
    static Ferramenta* criarPorTipo(char tipo, int serie);
};

// ========== REGADOR ==========
class Regador : public Ferramenta {
private:
    int capacidade;

public:
    Regador(int serie);
    
    char getTipo() const override { return 'g'; }
    std::string getNome() const override { return "Regador"; }
    void aplicar(Jardim& jardim, char linha, char coluna) override;
    bool estaGasta() const override { return capacidade <= 0; }
    std::string getInfo() const override;
    Ferramenta* clone() const override { return new Regador(*this); }
    
    int getCapacidade() const { return capacidade; }
};

// ========== ADUBO ==========
class Adubo : public Ferramenta {
private:
    int capacidade;

public:
    Adubo(int serie);
    
    char getTipo() const override { return 'a'; }
    std::string getNome() const override { return "Adubo"; }
    void aplicar(Jardim& jardim, char linha, char coluna) override;
    bool estaGasta() const override { return capacidade <= 0; }
    std::string getInfo() const override;
    Ferramenta* clone() const override { return new Adubo(*this); }
    
    int getCapacidade() const { return capacidade; }
};

// ========== TESOURA ==========
class Tesoura : public Ferramenta {
public:
    Tesoura(int serie) : Ferramenta(serie) {}
    
    char getTipo() const override { return 't'; }
    std::string getNome() const override { return "Tesoura"; }
    void aplicar(Jardim& jardim, char linha, char coluna) override;
    bool estaGasta() const override { return false; }
    std::string getInfo() const override;
    Ferramenta* clone() const override { return new Tesoura(*this); }
};

// ========== VASSOURA MAGICA (Custom - Original) ==========
class FerramentaZ : public Ferramenta {
private:
    int usos;

public:
    FerramentaZ(int serie);
    
    char getTipo() const override { return 'z'; }
    std::string getNome() const override { return "Vassoura Magica"; }
    void aplicar(Jardim& jardim, char linha, char coluna) override;
    bool estaGasta() const override { return usos <= 0; }
    std::string getInfo() const override;
    Ferramenta* clone() const override { return new FerramentaZ(*this); }
};

#endif
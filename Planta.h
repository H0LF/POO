#ifndef PLANTA_H
#define PLANTA_H

#include <string>

class Posicao;
class Jardim;

// Classe base abstrata
class Planta {
protected:
    int aguaAcumulada;
    int nutrientesAcumulados;
    int instantes; // contador de instantes desde criação

public:
    Planta(int agua, int nutrientes);
    virtual ~Planta() = default;

    // Métodos virtuais puros
    virtual char getTipo() const = 0;
    virtual std::string getNome() const = 0;
    virtual std::string getBeleza() const = 0;
    virtual void atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) = 0;
    virtual bool deveMorrer() const = 0;
    virtual void aoMorrer(Posicao& solo) = 0;
    virtual Planta* clone() const = 0;
    
    // Getters
    int getAgua() const { return aguaAcumulada; }
    int getNutrientes() const { return nutrientesAcumulados; }
    int getInstantes() const { return instantes; }
    
    // Info
    virtual std::string getInfo() const;
};

// ========== CACTO ==========
class Cacto : public Planta {
private:
    int instantesAguaAlta;
    int instantesNutrientesBaixos;
    int nutrientesAbsorvidos;

public:
    Cacto();
    
    char getTipo() const override { return 'c'; }
    std::string getNome() const override { return "Cacto"; }
    std::string getBeleza() const override { return "Neutro"; }
    
    void atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) override;
    bool deveMorrer() const override;
    void aoMorrer(Posicao& solo) override;
    Planta* clone() const override { return new Cacto(*this); }
};

// ========== ROSEIRA ==========
class Roseira : public Planta {
private:
    int aguaAbsorvida;
    int nutrientesAbsorvidos;
    bool rodeadaPorPlantas;

public:
    Roseira();
    
    char getTipo() const override { return 'r'; }
    std::string getNome() const override { return "Roseira"; }
    std::string getBeleza() const override { return "Bonita"; }
    
    void atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) override;
    bool deveMorrer() const override;
    void aoMorrer(Posicao& solo) override;
    Planta* clone() const override { return new Roseira(*this); }
};

// ========== ERVA DANINHA ==========
class ErvaDaninha : public Planta {
private:
    int instantesDesdeMultiplicacao;

public:
    ErvaDaninha();
    
    char getTipo() const override { return 'e'; }
    std::string getNome() const override { return "Erva Daninha"; }
    std::string getBeleza() const override { return "Feia"; }
    
    void atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) override;
    bool deveMorrer() const override;
    void aoMorrer(Posicao& solo) override;
    Planta* clone() const override { return new ErvaDaninha(*this); }
};

// ========== PLANTA CARNÍVORA (Exótica Original) ==========
class Exotica : public Planta {
private:
    int instantesSemComer;
    int plantasComidas;

public:
    Exotica();
    
    char getTipo() const override { return 'x'; }
    std::string getNome() const override { return "Exotica"; }
    std::string getBeleza() const override { return "Bonita"; }
    
    void atualizarInstante(Posicao& solo, Jardim& jardim, int linha, int coluna) override;
    bool deveMorrer() const override;
    void aoMorrer(Posicao& solo) override;
    Planta* clone() const override { return new Exotica(*this); }
};

#endif

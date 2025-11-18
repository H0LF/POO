#include "GestorComandos.h"
#include "Jardim.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <cctype>

GestorComandos::GestorComandos() : jardim(nullptr), jardimCriado(false) {}

GestorComandos::~GestorComandos() {
    delete jardim;
    for (auto& par : copias) {
        delete par.second;
    }
}

// ========== HELPERS ==========
std::vector<std::string> GestorComandos::dividirComando(const std::string& linha) {
    std::vector<std::string> resultado;
    std::istringstream iss(linha);
    std::string palavra;
    
    while (iss >> palavra) {
        resultado.push_back(palavra);
    }
    
    return resultado;
}

bool GestorComandos::validarPosicao(const std::string& pos, char& linha, char& coluna) {
    if (pos.length() != 2) return false;
    
    char l = pos[0];
    char c = pos[1];
    
    if ((l >= 'a' && l <= 'z') && (c >= 'a' && c <= 'z')) {
        linha = l;
        coluna = c;
        return true;
    }
    
    return false;
}

bool GestorComandos::validarInteiro(const std::string& str, int& valor) {
    std::istringstream iss(str);
    iss >> valor;
    return !iss.fail() && iss.eof() && valor >= 0;
}

// ========== PROCESSAMENTO PRINCIPAL ==========
bool GestorComandos::processarComando(const std::string& linha, bool& sair) {
    if (linha.empty()) return true;
    
    std::vector<std::string> palavras = dividirComando(linha);
    if (palavras.empty()) return true;
    
    std::string cmd = palavras[0];
    
    // Comandos que funcionam sem jardim criado
    if (cmd == "fim") {
        sair = true;
        return true;
    }
    
    if (cmd == "executa") {
        cmdExecuta(palavras);
        return true;
    }
    
    if (cmd == "jardim") {
        cmdJardim(palavras);
        return true;
    }
    
    // Todos os outros comandos requerem jardim criado
    if (!jardimCriado) {
        std::cout << "ERRO: Primeiro cria o jardim com: jardim <linhas> <colunas>\n";
        return false;
    }
    
    // Comandos de listagem
    if (cmd == "lplantas") {
        cmdLplantas();
    } else if (cmd == "lplanta") {
        cmdLplanta(palavras);
    } else if (cmd == "larea") {
        cmdLarea();
    } else if (cmd == "lsolo") {
        cmdLsolo(palavras);
    } else if (cmd == "lferr") {
        cmdLferr();
    }
    // Comandos de ação
    else if (cmd == "avanca") {
        cmdAvanca(palavras);
    } else if (cmd == "colhe") {
        cmdColhe(palavras);
    } else if (cmd == "planta") {
        cmdPlanta(palavras);
    } else if (cmd == "larga") {
        cmdLarga();
    } else if (cmd == "pega") {
        cmdPega(palavras);
    } else if (cmd == "compra") {
        cmdCompra(palavras);
    }
    // Comandos de movimento
    else if (cmd == "e" || cmd == "d" || cmd == "c" || cmd == "b") {
        cmdMovimento(cmd[0]);
    } else if (cmd == "entra") {
        cmdEntra(palavras);
    } else if (cmd == "sai") {
        cmdSai();
    }
    // Comandos de gestão de estado
    else if (cmd == "grava") {
        cmdGrava(palavras);
    } else if (cmd == "recupera") {
        cmdRecupera(palavras);
    } else if (cmd == "apaga") {
        cmdApaga(palavras);
    } else if (cmd == "ajuda" || cmd == "help" || cmd == "h") {
        cmdAjuda();
    }
    else {
        std::cout << "Comando desconhecido: " << cmd << "\n";
        std::cout << "Digite 'ajuda' para ver todos os comandos disponiveis.\n";
        return false;
    }
    
    return true;
}

// ========== COMANDOS ==========
void GestorComandos::cmdJardim(const std::vector<std::string>& params) {
    if (jardimCriado) {
        std::cout << "ERRO: Jardim ja foi criado!\n";
        return;
    }
    
    if (params.size() != 3) {
        std::cout << "ERRO: Uso: jardim <linhas> <colunas>\n";
        return;
    }
    
    int linhas, colunas;
    if (!validarInteiro(params[1], linhas) || !validarInteiro(params[2], colunas)) {
        std::cout << "ERRO: Dimensoes invalidas\n";
        return;
    }
    
    if (linhas < 1 || linhas > 26 || colunas < 1 || colunas > 26) {
        std::cout << "ERRO: Dimensoes devem estar entre 1 e 26\n";
        return;
    }
    
    jardim = new Jardim(linhas, colunas);
    jardimCriado = true;
    std::cout << "Jardim criado com " << linhas << "x" << colunas << "\n";
    jardim->mostrar();
}

void GestorComandos::cmdAvanca(const std::vector<std::string>& params) {
    int n = 1;
    
    if (params.size() > 1) {
        if (!validarInteiro(params[1], n) || n < 1) {
            std::cout << "ERRO: Numero de instantes invalido\n";
            return;
        }
    }
    
    for (int i = 0; i < n; ++i) {
        jardim->avancarInstante();
    }
    
    jardim->mostrar();
}

void GestorComandos::cmdLplantas() {
    jardim->listarPlantas();
}

void GestorComandos::cmdLplanta(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: lplanta <posicao>\n";
        return;
    }
    
    char linha, coluna;
    if (!validarPosicao(params[1], linha, coluna)) {
        std::cout << "ERRO: Posicao invalida\n";
        return;
    }
    
    std::cout << jardim->getInfoPlanta(linha, coluna) << "\n";
}

void GestorComandos::cmdLarea() {
    jardim->listarArea();
}

void GestorComandos::cmdLsolo(const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "ERRO: Uso: lsolo <posicao> [raio]\n";
        return;
    }
    
    char linha, coluna;
    if (!validarPosicao(params[1], linha, coluna)) {
        std::cout << "ERRO: Posicao invalida\n";
        return;
    }
    
    int raio = 0;
    if (params.size() > 2) {
        if (!validarInteiro(params[2], raio)) {
            std::cout << "ERRO: Raio invalido\n";
            return;
        }
    }
    
    if (raio == 0) {
        std::cout << jardim->getInfoPosicao(linha, coluna);
    } else {
        // Mostrar área ao redor
        int lIdx = Jardim::letraParaIndice(linha);
        int cIdx = Jardim::letraParaIndice(coluna);
        
        std::cout << "\n=== Area ao redor de (" << linha << coluna << ") raio " << raio << " ===\n";
        
        for (int i = lIdx - raio; i <= lIdx + raio; ++i) {
            for (int j = cIdx - raio; j <= cIdx + raio; ++j) {
                if (jardim->posicaoValidaIdx(i, j)) {
                    char l = Jardim::indiceParaLetra(i);
                    char c = Jardim::indiceParaLetra(j);
                    std::cout << jardim->getInfoPosicao(l, c);
                }
            }
        }
    }
}

void GestorComandos::cmdLferr() {
    std::cout << "\n=== Ferramentas do Jardineiro ===\n";
    std::cout << jardim->getJardineiro().listarFerramentas();
}

void GestorComandos::cmdColhe(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: colhe <posicao>\n";
        return;
    }
    
    char linha, coluna;
    if (!validarPosicao(params[1], linha, coluna)) {
        std::cout << "ERRO: Posicao invalida\n";
        return;
    }
    
    if (!jardim->jardineiroPodeColher()) {
        std::cout << "ERRO: Ja colheste o maximo de plantas neste turno\n";
        return;
    }
    
    if (jardim->colherPlanta(linha, coluna)) {
        std::cout << "Planta colhida!\n";
        jardim->mostrar();
    } else {
        std::cout << "ERRO: Nao ha planta nessa posicao\n";
    }
}

void GestorComandos::cmdPlanta(const std::vector<std::string>& params) {
    if (params.size() != 3) {
        std::cout << "ERRO: Uso: planta <posicao> <tipo>\n";
        std::cout << "Tipos: c (Cacto), r (Roseira), e (Erva), x (Exotica)\n";
        return;
    }
    
    char linha, coluna;
    if (!validarPosicao(params[1], linha, coluna)) {
        std::cout << "ERRO: Posicao invalida\n";
        return;
    }
    
    if (params[2].length() != 1) {
        std::cout << "ERRO: Tipo de planta invalido\n";
        return;
    }
    
    char tipo = params[2][0];
    
    if (!jardim->jardineiroPodePlantar()) {
        std::cout << "ERRO: Ja plantaste o maximo neste turno\n";
        return;
    }
    
    if (jardim->plantarPlanta(linha, coluna, tipo)) {
        std::cout << "Planta colocada!\n";
        jardim->mostrar();
    } else {
        std::cout << "ERRO: Nao foi possivel plantar\n";
    }
}

void GestorComandos::cmdLarga() {
    if (jardim->getJardineiro().largarFerramenta()) {
        std::cout << "Ferramenta largada\n";
    } else {
        std::cout << "Nao tens nenhuma ferramenta na mao\n";
    }
}

void GestorComandos::cmdPega(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: pega <numero_serie>\n";
        return;
    }
    
    int numSerie;
    if (!validarInteiro(params[1], numSerie)) {
        std::cout << "ERRO: Numero de serie invalido\n";
        return;
    }
    
    if (jardim->getJardineiro().pegarFerramenta(numSerie)) {
        std::cout << "Ferramenta na mao!\n";
    } else {
        std::cout << "ERRO: Nao tens ferramenta com esse numero\n";
    }
}

void GestorComandos::cmdCompra(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: compra <tipo>\n";
        std::cout << "Tipos: g (Regador), a (Adubo), t (Tesoura), z (Super Nutriente)\n";
        return;
    }
    
    if (params[1].length() != 1) {
        std::cout << "ERRO: Tipo de ferramenta invalido\n";
        return;
    }
    
    char tipo = params[1][0];
    int numSerie = jardim->getProximoNumSerie();
    
    if (jardim->getJardineiro().comprarFerramenta(tipo, numSerie)) {
        std::cout << "Ferramenta comprada!\n";
    } else {
        std::cout << "ERRO: Tipo de ferramenta invalido\n";
    }
}

void GestorComandos::cmdMovimento(char direcao) {
    if (!jardim->getJardineiro().estaDentro()) {
        std::cout << "ERRO: O jardineiro nao esta no jardim\n";
        return;
    }
    
    if (!jardim->jardineiroPodeMover()) {
        std::cout << "ERRO: Ja te moveste o maximo neste turno\n";
        return;
    }
    
    if (jardim->moverJardineiro(direcao)) {
        jardim->mostrar();
    } else {
        std::cout << "ERRO: Movimento invalido\n";
    }
}

void GestorComandos::cmdEntra(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: entra <posicao>\n";
        return;
    }
    
    char linha, coluna;
    if (!validarPosicao(params[1], linha, coluna)) {
        std::cout << "ERRO: Posicao invalida\n";
        return;
    }
    
    if (!jardim->posicaoValida(linha, coluna)) {
        std::cout << "ERRO: Posicao fora do jardim\n";
        return;
    }
    
    if (!jardim->jardineiroPodeEntrar()) {
        std::cout << "ERRO: Ja entraste/saiste o maximo neste turno\n";
        return;
    }
    
    jardim->getJardineiro().entrar(linha, coluna);
    jardim->decrementarEntradasSaidas();
    std::cout << "Jardineiro entrou em (" << linha << coluna << ")\n";
    jardim->mostrar();
}

void GestorComandos::cmdSai() {
    if (!jardim->getJardineiro().estaDentro()) {
        std::cout << "ERRO: O jardineiro nao esta no jardim\n";
        return;
    }
    
    if (!jardim->jardineiroPodeSair()) {
        std::cout << "ERRO: Ja entraste/saiste o maximo neste turno\n";
        return;
    }
    
    jardim->getJardineiro().sair();
    jardim->decrementarEntradasSaidas();
    std::cout << "Jardineiro saiu do jardim\n";
    jardim->mostrar();
}

void GestorComandos::cmdGrava(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: grava <nome>\n";
        return;
    }
    
    std::string nome = params[1];
    
    if (copias.find(nome) != copias.end()) {
        std::cout << "AVISO: Ja existe uma copia com este nome. Sera substituida.\n";
        delete copias[nome];
    }
    
    // Deep copy do jardim usando copy constructor
    copias[nome] = new Jardim(*jardim);
    
    std::cout << "Copia '" << nome << "' guardada com sucesso\n";
}

void GestorComandos::cmdRecupera(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: recupera <nome>\n";
        return;
    }
    
    std::string nome = params[1];
    
    if (copias.find(nome) == copias.end()) {
        std::cout << "ERRO: Nao existe copia com o nome '" << nome << "'\n";
        return;
    }
    
    // Destruir jardim atual
    if (jardim) {
        delete jardim;
    }
    
    // Restaurar cópia usando deep copy (mantém a cópia guardada)
    jardim = new Jardim(*copias[nome]);
    
    std::cout << "Copia '" << nome << "' restaurada com sucesso\n";
}

void GestorComandos::cmdApaga(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: apaga <nome>\n";
        return;
    }
    
    std::string nome = params[1];
    
    auto it = copias.find(nome);
    if (it != copias.end()) {
        delete it->second;
        copias.erase(it);
        std::cout << "Copia '" << nome << "' apagada\n";
    } else {
        std::cout << "ERRO: Copia '" << nome << "' nao existe\n";
    }
}

void GestorComandos::cmdExecuta(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "ERRO: Uso: executa <ficheiro>\n";
        return;
    }
    
    executarFicheiro(params[1]);
}

void GestorComandos::cmdAjuda() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "  COMANDOS DISPONIVEIS\n";
    std::cout << "========================================\n\n";
    
    std::cout << "CRIACAO DO JARDIM:\n";
    std::cout << "  jardim <l> <c>       Cria jardim com linhas e colunas (1-26)\n";
    std::cout << "                       Exemplo: jardim 10 10\n\n";
    
    std::cout << "SIMULACAO:\n";
    std::cout << "  avanca [n]           Avanca n instantes (padrao: 1)\n";
    std::cout << "                       Exemplo: avanca 5\n\n";
    
    std::cout << "LISTAGEM:\n";
    std::cout << "  lplantas             Lista todas as plantas do jardim\n";
    std::cout << "  lplanta <pos>        Info de planta especifica\n";
    std::cout << "                       Exemplo: lplanta dd\n";
    std::cout << "  larea                Lista todas as posicoes nao vazias\n";
    std::cout << "  lsolo <pos> [raio]   Info do solo (com raio opcional)\n";
    std::cout << "                       Exemplo: lsolo dd 2\n";
    std::cout << "  lferr                Lista ferramentas do jardineiro\n\n";
    
    std::cout << "PLANTAS:\n";
    std::cout << "  planta <pos> <tipo>  Planta nova planta\n";
    std::cout << "                       Tipos: c=Cacto, r=Roseira,\n";
    std::cout << "                              e=Erva, x=Exotica\n";
    std::cout << "                       Exemplo: planta dd c\n";
    std::cout << "  colhe <pos>          Colhe planta da posicao\n";
    std::cout << "                       Exemplo: colhe dd\n\n";
    
    std::cout << "FERRAMENTAS:\n";
    std::cout << "  compra <tipo>        Compra ferramenta\n";
    std::cout << "                       Tipos: g=Regador, a=Adubo,\n";
    std::cout << "                              t=Tesoura, z=SuperNutriente\n";
    std::cout << "                       Exemplo: compra g\n";
    std::cout << "  pega <numero>        Pega ferramenta pelo numero de serie\n";
    std::cout << "                       Exemplo: pega 1\n";
    std::cout << "  larga                Larga ferramenta da mao\n\n";
    
    std::cout << "MOVIMENTO DO JARDINEIRO:\n";
    std::cout << "  entra <pos>          Jardineiro entra no jardim\n";
    std::cout << "                       Exemplo: entra dd\n";
    std::cout << "  sai                  Jardineiro sai do jardim\n";
    std::cout << "  e                    Move para esquerda\n";
    std::cout << "  d                    Move para direita\n";
    std::cout << "  c                    Move para cima\n";
    std::cout << "  b                    Move para baixo\n\n";
    
    std::cout << "GESTAO DE ESTADO:\n";
    std::cout << "  grava <nome>         Guarda copia do jardim\n";
    std::cout << "  recupera <nome>      Recupera copia guardada\n";
    std::cout << "  apaga <nome>         Apaga copia guardada\n\n";
    
    std::cout << "OUTROS:\n";
    std::cout << "  executa <ficheiro>   Executa comandos de ficheiro\n";
    std::cout << "                       Exemplo: executa teste.txt\n";
    std::cout << "  ajuda / help / h     Mostra esta ajuda\n";
    std::cout << "  fim                  Encerra o programa\n\n";
    
    std::cout << "NOTAS:\n";
    std::cout << "  - Posicoes: aa, ab, ..., dd, de, ... (linha+coluna)\n";
    std::cout << "  - Limites por turno: 10 movimentos, 2 plantacoes,\n";
    std::cout << "    5 colheitas, 1 entrada/saida\n";
    std::cout << "  - Use 'avanca' para resetar contadores\n";
    std::cout << "========================================\n\n";
}

void GestorComandos::executarFicheiro(const std::string& nomeFicheiro) {
    std::ifstream ficheiro(nomeFicheiro);
    
    if (!ficheiro.is_open()) {
        std::cout << "ERRO: Nao foi possivel abrir o ficheiro '" << nomeFicheiro << "'\n";
        return;
    }
    
    std::cout << "\n=== Executando comandos de " << nomeFicheiro << " ===\n";
    
    std::string linha;
    int numeroLinha = 0;
    bool sair = false;
    
    while (std::getline(ficheiro, linha) && !sair) {
        numeroLinha++;
        
        // Ignorar linhas vazias e comentários
        if (linha.empty() || linha[0] == '#') continue;
        
        std::cout << "\n> " << linha << "\n";
        processarComando(linha, sair);
    }
    
    ficheiro.close();
    std::cout << "\n=== Fim de execucao de " << nomeFicheiro << " ===\n";
}

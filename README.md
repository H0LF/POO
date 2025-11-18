# Simulador de Jardim - POO 2025/26

## Compilação

### Com g++ (direto):

```bash
g++ -std=c++17 -Wall -Wextra -o jardim.exe main.cpp GestorComandos.cpp Jardim.cpp Jardineiro.cpp Ferramenta.cpp Planta.cpp
```

### Com CMake:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Execução

```bash
./jardim.exe
```

Ou executar comandos de um ficheiro:

```bash
./jardim.exe
> executa teste.txt
```

## Comandos Disponíveis

### Criação do Jardim

- `jardim <linhas> <colunas>` - Cria o jardim (obrigatório como primeiro comando)

### Simulação

- `avanca [n]` - Avança n instantes (padrão: 1)

### Listagem de Informação

- `lplantas` - Lista todas as plantas no jardim
- `lplanta <pos>` - Info sobre planta em posição específica (ex: `lplanta dd`)
- `larea` - Lista todas as posições não vazias
- `lsolo <pos> [raio]` - Info sobre solo em posição (ex: `lsolo dd 2`)
- `lferr` - Lista ferramentas do jardineiro

### Plantas

- `planta <pos> <tipo>` - Planta uma nova planta (ex: `planta dd c`)
  - `c` = Cacto
  - `r` = Roseira
  - `e` = Erva Daninha
  - `x` = Exótica
- `colhe <pos>` - Colhe planta (ex: `colhe dd`)

### Ferramentas

- `compra <tipo>` - Compra ferramenta (ex: `compra g`)
  - `g` = Regador
  - `a` = Adubo
  - `t` = Tesoura
  - `z` = Super Nutriente
- `pega <numero>` - Pega ferramenta (ex: `pega 1`)
- `larga` - Larga ferramenta da mão

### Movimento do Jardineiro

- `entra <pos>` - Jardineiro entra no jardim (ex: `entra dd`)
- `sai` - Jardineiro sai do jardim
- `e` - Move para esquerda
- `d` - Move para direita
- `c` - Move para cima
- `b` - Move para baixo

### Gestão de Estado

- `grava <nome>` - Guarda cópia do jardim
- `recupera <nome>` - Recupera cópia guardada
- `apaga <nome>` - Apaga cópia

### Outros

- `executa <ficheiro>` - Executa comandos de ficheiro
- `fim` - Encerra o programa

## Regras por Turno (Instante)

- Movimentos: máximo 10
- Plantações: máximo 2
- Colheitas: máximo 5
- Entradas/Saídas: máximo 1

## Estrutura do Código

### Classes Principais

**Hierarquia de Plantas (Polimorfismo):**

- `Planta` (base abstrata)
  - `Cacto`
  - `Roseira`
  - `Erva Daninha`
  - `Exotica`

**Hierarquia de Ferramentas (Polimorfismo):**

- `Ferramenta` (base abstrata)
  - `Regador` - Adiciona água (capacidade: 200, dose: 10)
  - `Adubo` - Adiciona nutrientes (capacidade: 100, dose: 10)
  - `Tesoura` - Remove plantas feias (infinita)
  - `FerramentaZ` - Super nutriente (5 usos, +50 nutrientes)

**Outras Classes:**

- `Jardim` - Grelha dinâmica (sem uso de vector/array STL para solo)
- `Jardineiro` - Controla ferramentas e movimento
- `Posicao` - Solo com água, nutrientes, planta e ferramenta
- `GestorComandos` - Parser e execução de comandos
- `Settings` - Constantes configuráveis

## Características Implementadas

### ✅ Meta 1

- Validação de comandos
- Parsing sem stoi (usa stringstream)
- Estrutura orientada a objetos

### ✅ Meta 2

- Simulação completa com instantes
- Plantas crescem, morrem e multiplicam-se
- Ferramentas funcionais com efeitos no solo
- Contador de ações por turno
- Sistema de movimento do jardineiro
- Ferramenta na mão aplica-se automaticamente
- Execução de comandos de ficheiro

### 🚧 Funcionalidades Parciais

- Grava/Recupera/Apaga (esqueleto implementado, requer copy constructor profundo)

## Exemplos de Uso

### Exemplo 1: Plantar e Observar

```
jardim 5 5
entra cc
planta cc c
planta cd r
avanca 10
lplantas
```

### Exemplo 2: Usar Ferramentas

```
jardim 6 6
entra dd
compra g
pega 1
avanca 5
lsolo dd
```

### Exemplo 3: Ficheiro de Comandos

Criar ficheiro `meu_teste.txt`:

```
jardim 8 8
entra dd
planta dd c
planta ee r
avanca 20
lplantas
```

Executar:

```
> executa meu_teste.txt
```

## Notas de Implementação

1. **Sem stoi**: Usa `std::istringstream` para conversão de strings
2. **Sem STL para grelha**: Array dinâmico 2D (Posicao\*\*)
3. **Polimorfismo**: Classes base abstratas para Planta e Ferramenta
4. **RAII**: Gestão automática de memória com destructors
5. **C++ idiomático**: Usa características modernas do C++17

## Comportamento das Plantas

### Cacto

- Absorve 25% da água do solo
- Absorve até 5 nutrientes
- Morre se água > 100 por 3 instantes OU nutrientes < 1 por >3 instantes
- Multiplica-se se nutrientes > 100 e água > 50

### Roseira

- Inicial: 25 água, 25 nutrientes
- Perde 4 água e 4 nutrientes por instante
- Absorve 5 água e 8 nutrientes do solo
- Morre se água/nutrientes < 1 OU nutrientes > 199
- Multiplica-se se nutrientes > 100

### Erva Daninha

- Inicial: 5 água, 5 nutrientes
- Absorve 1 água e 1 nutriente por instante
- Morre após 60 instantes
- Multiplica-se (matando planta vizinha) se nutrientes > 30 a cada 5 instantes

### Exótica (Custom)

- Absorve 15 nutrientes a cada 3 instantes
- Multiplica-se a cada 10 instantes se nutrientes > 50
- Morre se nutrientes <= 0

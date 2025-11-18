# 🎯 GUIA RÁPIDO - Simulador de Jardim

## ⚡ COMEÇAR RAPIDAMENTE

### Windows

```bash
# 1. Compilar
compilar.bat

# 2. Executar
jardim.exe
```

### Linux/Mac

```bash
# 1. Compilar
g++ -std=c++17 -Wall -o jardim main.cpp GestorComandos.cpp Jardim.cpp Jardineiro.cpp Ferramenta.cpp Planta.cpp

# 2. Executar
./jardim
```

---

## 📝 COMANDOS ESSENCIAIS

```bash
# Criar jardim (OBRIGATÓRIO PRIMEIRO)
jardim 10 10

# Jardineiro entra
entra ee

# Plantar
planta ee c    # Cacto
planta ef r    # Roseira
planta eg e    # Erva Daninha
planta eh x    # Exótica

# Avançar tempo
avanca         # 1 instante
avanca 10      # 10 instantes

# Ver estado
lplantas       # Todas as plantas
larea          # Área do jardim
lferr          # Ferramentas

# Mover (com jardineiro dentro)
e              # Esquerda
d              # Direita
c              # Cima
b              # Baixo

# Ferramentas
compra g       # Comprar regador
pega 1         # Pegar ferramenta #1
larga          # Largar ferramenta

# Sair
fim
```

---

## 🎮 EXEMPLOS PRÁTICOS

### Exemplo 1: Ver Cactos Crescerem

```
jardim 6 6
entra cc
planta cc c
avanca 30
lplantas
```

### Exemplo 2: Regar Roseiras

```
jardim 8 8
entra dd
planta dd r
compra g
pega 1
avanca 20
lsolo dd
```

### Exemplo 3: Erva Daninha Invasora

```
jardim 10 10
entra ee
planta ee e
planta ef c
avanca 40
lplantas
```

### Exemplo 4: Executar de Ficheiro

```
jardim.exe
> executa teste_completo.txt
```

---

## 📚 FICHEIROS IMPORTANTES

- **README.md** - Documentação completa
- **RESUMO_PROJETO.md** - Overview técnico
- **CHANGELOG.md** - Alterações detalhadas
- **teste.txt** - Teste básico
- **teste_completo.txt** - Teste abrangente

---

## 🐛 PROBLEMAS COMUNS

### "Comando desconhecido"

- Verifica se escreveste tudo em minúsculas
- Exemplo: `JARDIM` ❌ → `jardim` ✅

### "Primeiro cria o jardim"

- Tens de executar `jardim <l> <c>` antes de tudo

### "Ja X o maximo neste turno"

- Limites por turno atingidos
- Faz `avanca` para resetar

### "Movimento invalido"

- Jardineiro não está no jardim (faz `entra`)
- Tentaste sair dos limites

---

## ✅ VERIFICAÇÃO PRÉ-ENTREGA

```bash
# 1. Compila?
g++ -std=c++17 -Wall -Wextra -o jardim ...
# Deve dar 0 erros, 0 warnings

# 2. Executa?
./jardim
> jardim 5 5
> fim
# Deve funcionar sem crashes

# 3. Plantas funcionam?
> jardim 5 5
> entra cc
> planta cc c
> avanca 10
> lplantas
# Deve mostrar o cacto

# 4. Ficheiros incluídos?
# - Todos os .h e .cpp
# - CMakeLists.txt
# - README.md
```

---

## 🎓 PARA A DEFESA

### Saber Explicar

1. **Polimorfismo**: Como Planta/Ferramenta são abstratas
2. **Parsing**: Como funciona sem stoi
3. **Multiplicação**: Como plantas se reproduzem
4. **Memória**: Como geres new/delete
5. **Turnos**: Como funcionam os limites

### Possíveis Alterações

Se pedirem para mudar Settings.h:

```cpp
// Exemplo: Cacto cresce mais rápido
Settings::Cacto::multiplica_nutrientes_maior = 50;  // era 100
```

Basta recompilar, não precisa mudar código!

---

## 🚀 DICAS FINAIS

✅ **Testa tudo antes de entregar**
✅ **Lê os avisos do compilador**
✅ **Comenta código não óbvio**
✅ **Formata consistentemente**
✅ **Usa nomes descritivos**

💡 **Na defesa:**

- Fala com confiança
- Admite se não sabes algo
- Mostra o código funcionando
- Explica decisões de design

---

**BOA SORTE! 🍀**

---

## 📞 AJUDA RÁPIDA

```bash
# Lista de tipos
Plantas: c r e x
Ferramentas: g a t z
Direções: e d c b

# Formato de posições
aa ab ac ... (linha + coluna)
Exemplo: dd = linha 'd', coluna 'd'

# Instantes/Turnos
avanca = avança tempo
Limites resetam a cada avanca
```

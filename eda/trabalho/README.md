# Benchmark de Estruturas de Dados Híbridas: Hash Table + Skip List (Modelo Redis ZSET)

Este projeto implementa e avalia experimentalmente o desempenho da combinação das estruturas de dados **Tabela de Dispersão (*Hash Table*)** e **Lista de Saltos (*Skip List*)**, arquitetura utilizada nativamente pelo banco de dados NoSQL em memória **Redis** para implementar conjuntos ordenados (*Sorted Sets* / `ZSET`).

---

## 🎯 Objetivo

Demonstrar empiricamente como a união dessas duas estruturas compensa as limitações assintóticas individuais de cada uma em operações de leitura pontual e leitura por intervalo:

| Operação | Hash Table Isolada | Skip List Isolada | Estrutura Híbrida (`ZSET`) |
| :--- | :---: | :---: | :---: |
| **Inserção** | $O(1)$ médio | $O(\log N)$ | $O(\log N)$ |
| **Busca Pontual por Chave** (`ZSCORE`) | **$O(1)$ médio** | $O(N)$ *(sem índice por chave)* | **$O(1)$ médio** *(via Hash Table)* |
| **Busca por Intervalo de Valor** (`ZRANGEBYSCORE`) | $O(N)$ *(Full Scan)* | **$O(\log N + M)$** | **$O(\log N + M)$** *(via Skip List)* |

---

## 🏗️ Arquitetura do Código (`benchmark_zset_csv.c`)

O programa foi escrito em **C (padrão C11)** sem dependências externas para garantir controle total sobre a alocação de memória, ponteiros e ciclos de CPU:

1. **Tabela de Dispersão (*Hash Table*):**
   * Utiliza a função hash **DJB2** (`hash * 33 + c`) com deslocamento de bits (`<< 5`).
   * Dimensionamento em potências de 2 com endereçamento via máscara de bits (`hash & mask`), substituindo operações custosas de módulo (`%`).
   * Tratamento de colisões por encadeamento separado (*Separate Chaining*) com contagem de colisões.
2. **Lista de Saltos (*Skip List*):**
   * Implementada com os parâmetros nativos do Redis: probabilidade de promoção de nível $P = 0{,}25$ e altura máxima de $32$ níveis (`SKIPLIST_MAXLEVEL = 32`).
   * Ordenação primária por pontuação (`score`) e desempate lexicográfico pela chave (`key`).
3. **Estrutura Híbrida (`HybridZSet`):**
   * Mantém ambas as estruturas sincronizadas na inserção e roteia consultas pontuais para a *Hash Table* e consultas por intervalo para a *Skip List*.
4. **Bateria de Testes Automatizada:**
   * Executa cargas crescentes de volume ($N = 10.000$ até $500.000$ registros) sob dois cenários:
     * **`Uniforme`:** Pontuações dispersas aleatoriamente. Simulação onde a ocorrência de colisões é extremamente baixa, como processar timestamp de eventos independentes ou tempos de latência de rede.
     * **`Empates_Massivos`:** Alta taxa de colisões de *score* (forçando desempate por string na *Skip List*). Simulação de classificação discreta ou agrupamento por categorias, como avaliações por estrelas em aplicativos ou faixas etárias.
   * Mede o tempo com precisão de nanossegundos (`CLOCK_MONOTONIC`) e exporta todas as métricas para o arquivo `resultados_benchmark.csv`.

---

## ⚙️ Pré-requisitos

* **Compilador C:** `gcc` (com suporte ao padrão C11).
* **Automação de Build:** `make` (Linux/macOS) ou `mingw32-make` / MSYS2 / Git Bash (Windows 11).

---

## 🚀 Como Compilar e Executar (via `Makefile`)

O `Makefile` incluído detecta automaticamente o sistema operacional (**Linux** ou **Windows 11**) e ajusta a extensão do binário e os comandos de terminal.

### No Linux / macOS (ou Git Bash / MSYS2 no Windows)

1. **Apenas compilar o executável:**
   ```bash
   make
   ```
   *(Gera o binário otimizado `-O2` chamado `benchmark_zset` ou `benchmark_zset.exe`)*

2. **Compilar e rodar o benchmark imediatamente:**
   ```bash
   make run
   ```

3. **Limpar binários e resultados anteriores:**
   ```bash
   make clean
   ```

### No Windows 11 (Prompt de Comando / PowerShell com MinGW)

Caso utilize o `mingw32-make` nativo no CMD ou PowerShell:

```powershell
mingw32-make
mingw32-make run
```

Para limpar os arquivos gerados:
```powershell
mingw32-make clean
```

---

## 📊 Saída Gerada (`resultados_benchmark.csv`)

Ao final da execução, o programa cria o arquivo `resultados_benchmark.csv` na raiz do diretório contendo as seguintes colunas (tempos em milissegundos):

* `Cenario`: Perfil de distribuição da massa de testes (`Uniforme` ou `Empates_Massivos`).
* `N`: Quantidade de registros inseridos.
* `Colisoes_Hash`: Total de colisões registradas nos *buckets* da Tabela Hash.
* `Insert_Hash_ms`, `Insert_Skip_ms`, `Insert_Hibrido_ms`: Tempo total de inserção de $N$ elementos.
* `Point_Hash_ms`, `Point_Skip_ms`, `Point_Hibrido_ms`: Tempo para executar $5.000$ buscas pontuais por chave.
* `Range_Hash_ms`, `Range_Skip_ms`, `Range_Hibrido_ms`: Tempo para executar $500$ buscas por intervalo de pontuação (~1% do domínio).

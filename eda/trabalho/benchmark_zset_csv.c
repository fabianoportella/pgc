// ============================================================================
// CURSO DE ESTRUTURA DE DADOS E ALGORITMOS I (EM C/C++)
// TRABALHO: IMPLEMENTAÇÃO DE TESTES SOBRE ESTRUTURA COM HASH TABLE + SKIP LIST
// PROFESSOR IGOR MACHADO COELHO
// ALUNOS: DARCIO LEITE MARIO
//         FABIANO DE AZEVEDO PORTELLA
// ============================================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define SKIPLIST_MAXLEVEL 32
#define SKIPLIST_P 0.25

// ============================================================================
// 1. TABELA DE DISPERSAO (HASH TABLE)
// ============================================================================
typedef struct HashEntry {
    char *key;
    double score;
    struct HashEntry *next;
} HashEntry;

typedef struct HashTable {
    HashEntry **buckets;
    size_t size;
    size_t mask;
    size_t collisions;
} HashTable;

// Funcao hashFunction
// Transforma uma chave String em um numero inteiro de 64 bits (uint64_t) para indexacao na Hash Table utilizando o algoritmo DJB2 (hash * 33 + c)
// Utiliza o deslocamento de bits para multiplicar o hash por 33, que e uma operacao eficiente em termos de desempenho, reduzindo ciclos de CPU.
uint64_t hashFunction(const char *str) {
    uint64_t hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

// Funcao createHashTable
// Aloca e inicializa a estrutura principal da Tabela Hash na memoria RAM
// Define a mascara de bits (size - 1) para substituir a operacao de modulo (%) por uma operacao logica AND (&), 
// exatamente como o Redis faz para acelerar o enderecamento.
HashTable* createHashTable(size_t size) {
    HashTable *ht = malloc(sizeof(HashTable));
    ht->size = size;
    ht->mask = size - 1;
    ht->collisions = 0;
    ht->buckets = calloc(size, sizeof(HashEntry*));
    return ht;
}

// Funcao freeHashTable
// Percorre todos os buckets e listas encadeadas liberando a memoria alocada dinamicamente (free), 
// evitando vazamentos de memoria (memory leaks) entre os ciclos do benchmark.
void freeHashTable(HashTable *ht) {
    for (size_t i = 0; i < ht->size; i++) {
        HashEntry *curr = ht->buckets[i];
        while (curr != NULL) {
            HashEntry *temp = curr;
            curr = curr->next;
            free(temp->key);
            free(temp);
        }
    }
    free(ht->buckets);
    free(ht);
}

// Funcao htInsert
// Insere um novo par (chave, pontuacao) na tabela ou atualiza a pontuacao caso a chave ja exista. Complexidade: O(1).
// Resolve colisoes inserindo o novo no no início da lista encadeada (Chaining) daquele bucket e incrementa o contador 
// ht->collisions para analise estatistica.
void htInsert(HashTable *ht, const char *key, double score) {
    uint64_t index = hashFunction(key) & ht->mask;
    HashEntry *current = ht->buckets[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            current->score = score;
            return;
        }
        current = current->next;
    }

    if (ht->buckets[index] != NULL) {
        ht->collisions++;
    }

    HashEntry *newEntry = malloc(sizeof(HashEntry));
    newEntry->key = strdup(key);
    newEntry->score = score;
    newEntry->next = ht->buckets[index];
    ht->buckets[index] = newEntry;
}

// Funcao htGetScore
// Realiza a busca pontual (Point Query) pela chave para recuperar seu score. Complexidade: O(1).
// Calcula o indice via hash e acessa diretamente o endereco de memoria correspondente.
int htGetScore(HashTable *ht, const char *key, double *outScore) {
    uint64_t index = hashFunction(key) & ht->mask;
    HashEntry *current = ht->buckets[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            *outScore = current->score;
            return 1;
        }
        current = current->next;
    }
    return 0;
}

// Funcao htRangeByScore
// Demonstra o ponto fraco da Tabela Hash ao realizar uma busca por intervalo de pontuacao. Complexidade: (O(N)). 
// Como os dados nao estao ordenados, a funcao e obrigada a varrer todos os buckets e nos da tabela (Full Scan).
int htRangeByScore(HashTable *ht, double min, double max) {
    int count = 0;
    for (size_t i = 0; i < ht->size; i++) {
        HashEntry *current = ht->buckets[i];
        while (current != NULL) {
            if (current->score >= min && current->score <= max) {
                count++;
            }
            current = current->next;
        }
    }
    return count;
}

// ============================================================================
// 2. LISTA DE SALTOS (SKIP LIST)
// ============================================================================
typedef struct SkipListNode {
    char *key;
    double score;
    struct SkipListNode **forward;
} SkipListNode;

typedef struct SkipList {
    int level;
    SkipListNode *header;
} SkipList;

// Funcao createSkipNode
// Cria um no individual da Skip List, alocando dinamicamente seu vetor de ponteiros de avanço (forward) 
// de acordo com a altura (level) sorteada para aquele no.
SkipListNode* createSkipNode(int level, const char *key, double score) {
    SkipListNode *node = malloc(sizeof(SkipListNode));
    node->key = key ? strdup(key) : NULL;
    node->score = score;
    node->forward = calloc(level, sizeof(SkipListNode*));
    return node;
}

// Funcao createSkipList
// Cria a estrutura principal da Skip List, inicializando o nivel atual como 1 e criando um no cabecalho (header) com nivel maximo.
// O no cabecalho nao armazena chave nem pontuacao, servindo apenas como ponto de partida para todas as buscas e insercoes.
SkipList* createSkipList() {
    SkipList *sl = malloc(sizeof(SkipList));
    sl->level = 1;
    sl->header = createSkipNode(SKIPLIST_MAXLEVEL, NULL, 0);
    return sl;
}

// Funcao freeSkipList
// Libera toda a memoria alocada para a Skip List, percorrendo todos os nos e liberando seus ponteiros de avanço (forward) e chaves (key).
// Evita vazamentos de memoria (memory leaks) entre os ciclos do benchmark.
void freeSkipList(SkipList *sl) {
    SkipListNode *curr = sl->header;
    while (curr != NULL) {
        SkipListNode *temp = curr;
        curr = curr->forward[0];
        if (temp->key) free(temp->key);
        free(temp->forward);
        free(temp);
    }
    free(sl);
}

// Funcao randomLevel
// Gera um nivel aleatorio para um novo no da Skip List, seguindo a distribuicao de probabilidade especificada.
// A cada incremento de nivel, a probabilidade de continuar subindo diminui, garantindo que a maioria dos nos fique nos niveis mais baixos.
int randomLevel() {
    int level = 1;
    while ((rand() & 0xFFFF) < (SKIPLIST_P * 0xFFFF)) {
        level++;
    }
    return (level < SKIPLIST_MAXLEVEL) ? level : SKIPLIST_MAXLEVEL;
}

// Funcao slInsert
// Insere um novo no na Skip List, atualizando os ponteiros de avanço (forward) dos nos existentes.
// Se a chave ja existir, atualiza a pontuacao correspondente. Complexidade: O(log N).
// A funcao percorre os niveis da Skip List de cima para baixo, encontrando a posicao correta para insercao e ajustando os ponteiros.
// Utiliza o vetor auxiliar update[] para registrar os ultimos nos visitados em cada nivel antes de descer, permitindo religar os 
// ponteiros de salto instantaneamente apos criar o novo no.
void slInsert(SkipList *sl, const char *key, double score) {
    SkipListNode *update[SKIPLIST_MAXLEVEL];
    SkipListNode *current = sl->header;

    for (int i = sl->level - 1; i >= 0; i--) {
        while (current->forward[i] != NULL &&
              (current->forward[i]->score < score ||
              (current->forward[i]->score == score && strcmp(current->forward[i]->key, key) < 0))) {
            current = current->forward[i];
        }
        update[i] = current;
    }

    int lvl = randomLevel();
    if (lvl > sl->level) {
        for (int i = sl->level; i < lvl; i++) {
            update[i] = sl->header;
        }
        sl->level = lvl;
    }

    SkipListNode *newNode = createSkipNode(lvl, key, score);
    for (int i = 0; i < lvl; i++) {
        newNode->forward[i] = update[i]->forward[i];
        update[i]->forward[i] = newNode;
    }
}

// Funcao slGetScoreByKey
// Realiza a busca pontual (Point Query) pela chave para recuperar seu score. Complexidade: O(log N).
// Demonstra o ponto fraco da Skip List isolada ao buscar um registro apenas pela sua chave.
// Como a lista e ordenada pelo score e nao pela key, não e possivel usar os saltos superiores, 
// forcando uma busca linear no nivel 0.
int slGetScoreByKey(SkipList *sl, const char *key, double *outScore) {
    SkipListNode *current = sl->header->forward[0];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            *outScore = current->score;
            return 1;
        }
        current = current->forward[0];
    }
    return 0;
}

// Funcao slRangeByScore
// Realiza a busca por intervalo de pontuacao (Range Query) na Skip List, contando quantos nos possuem score dentro do intervalo [min, max].
// Complexidade: O(log N + M), onde M e o numero de nos encontrados no intervalo. Demonstra o ponto forte da Skip List ao realizar buscas por score
// aproveitando a ordenacao e os saltos superiores para acelerar a localizacao do primeiro no valido.
// A funcao percorre os niveis superiores para encontrar rapidamente o primeiro no com score >= min (O(log N)) ate encontrar o primeiro elemento maior ou igual a min, 
// e a partir dele caminha linearmente pelo nivel 0 (forward[0]) contando os M elementos ate ultrapassar max.
int slRangeByScore(SkipList *sl, double min, double max) {
    SkipListNode *current = sl->header;
    int count = 0;

    for (int i = sl->level - 1; i >= 0; i--) {
        while (current->forward[i] != NULL && current->forward[i]->score < min) {
            current = current->forward[i];
        }
    }
    current = current->forward[0];

    while (current != NULL && current->score <= max) {
        count++;
        current = current->forward[0];
    }
    return count;
}

// ============================================================================
// 3. ESTRUTURA HIBRIDA (ZSET DO REDIS)
// ============================================================================
typedef struct HybridZSet {
    HashTable *ht;
    SkipList *sl;
} HybridZSet;

// Funcao createZSet
// Cria a estrutura hibrida, alocando dinamicamente a Hash Table e a Skip List.
HybridZSet* createZSet(size_t htSize) {
    HybridZSet *zset = malloc(sizeof(HybridZSet));
    zset->ht = createHashTable(htSize);
    zset->sl = createSkipList();
    return zset;
}

// Funcao freeZSet
// Libera toda a memoria alocada para a estrutura hibrida, chamando as funcoes de liberacao da Hash Table e da Skip List.
void freeZSet(HybridZSet *zset) {
    freeHashTable(zset->ht);
    freeSkipList(zset->sl);
    free(zset);
}

// Funcao zsetAdd
// Insere um novo par (chave, pontuacao) na estrutura hibrida, atualizando tanto a Hash Table quanto a Skip List. Complexidade: O(log N).
void zsetAdd(HybridZSet *zset, const char *key, double score) {
    htInsert(zset->ht, key, score);
    slInsert(zset->sl, key, score);
}

// Funcao zsetScore
// Realiza a busca pontual (Point Query) pela chave na estrutura hibrida, retornando o score correspondente. Complexidade: O(1).
// A funcao delega a busca para a Hash Table, que e mais eficiente para consultas por chave. Equivalente ao comando ZSCORE do Redis.
int zsetScore(HybridZSet *zset, const char *key, double *outScore) {
    return htGetScore(zset->ht, key, outScore);
}

// Funcao zsetRangeByScore
// Realiza a busca por intervalo de pontuacao (Range Query) na estrutura hibrida, 
// contando quantos nos possuem score dentro do intervalo [min, max]. Complexidade: O(log N + M).
// A funcao delega a busca para a Skip List, que e mais eficiente para consultas por score. Equivalente ao comando ZRANGEBYSCORE do Redis.
int zsetRangeByScore(HybridZSet *zset, double min, double max) {
    return slRangeByScore(zset->sl, min, max);
}

// ============================================================================
// 4. UTILITARIOS DE TEMPO E POTENCIA DE 2
// ============================================================================

// Funcao getTimeMs
// Retorna o tempo atual em milissegundos utilizando a funcao clock_gettime com CLOCK_MONOTONIC,
// garantindo que o tempo nao seja afetado por ajustes de relogio do sistema operacional.
double getTimeMs() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (ts.tv_sec * 1000.0) + (ts.tv_nsec / 1000000.0);
}

// Funcao nextPowerOfTwo
// Calcula a proxima potencia de 2 maior que o volume de dados N, simulando o redimensionamento de buckets do Redis 
// para manter o fator de carga equilibrado e preservar o desempenho O(1) da Hash Table (simula o resize do Redis).
// Utiliza deslocamento de bits para multiplicar por 2, evitando multiplicacoes e divisoes que sao mais lentas.
size_t nextPowerOfTwo(size_t n) {
    size_t p = 1;
    while (p < n) p <<= 1;
    return p;
}

// ============================================================================
// 5. EXECUTOR DE CENARIOS E GERADOR DE CSV
// ============================================================================

// Funcao runExperiment
// Executa uma bateria completa de testes para um tamanho N especifico: gera a massa de dados sintetica, 
// mede isoladamente os tempos de insercao, busca pontual e busca por intervalo nas tres arquiteturas (Hash, Skip List e Hibrida), 
// grava os resultados no arquivo CSV e limpa a memoria.
void runExperiment(FILE *csv, const char *cenario, int N, int highTieRate) {
    const int POINT_QUERIES = 5000;
    const int RANGE_QUERIES = 500;
    size_t htSize = nextPowerOfTwo(N);

    printf("Executando [%s] com N = %d (Buckets Hash = %zu)...\n", cenario, N, htSize);

    char **keys = malloc(N * sizeof(char*));
    double *scores = malloc(N * sizeof(double));

    for (int i = 0; i < N; i++) {
        keys[i] = malloc(32);
        sprintf(keys[i], "user:player_%07d", i);
        if (highTieRate) {
            scores[i] = (double)(rand() % 100); // Muitos empates (0 a 99)
        } else {
            scores[i] = (double)(rand() % 1000000) / 10.0; // Disperso (0.0 a 100.000,0)
        }
    }

    HashTable *htOnly = createHashTable(htSize);
    SkipList *slOnly = createSkipList();
    HybridZSet *zset = createZSet(htSize);

    // 1. Insercao
    double t0 = getTimeMs();
    for (int i = 0; i < N; i++) htInsert(htOnly, keys[i], scores[i]);
    double tHashInsert = getTimeMs() - t0;

    t0 = getTimeMs();
    for (int i = 0; i < N; i++) slInsert(slOnly, keys[i], scores[i]);
    double tSkipInsert = getTimeMs() - t0;

    t0 = getTimeMs();
    for (int i = 0; i < N; i++) zsetAdd(zset, keys[i], scores[i]);
    double tHybridInsert = getTimeMs() - t0;

    // 2. Busca Pontual (Point Query)
    double dummyScore;
    t0 = getTimeMs();
    for (int i = 0; i < POINT_QUERIES; i++) htGetScore(htOnly, keys[rand() % N], &dummyScore);
    double tHashPoint = getTimeMs() - t0;

    t0 = getTimeMs();
    for (int i = 0; i < POINT_QUERIES; i++) slGetScoreByKey(slOnly, keys[rand() % N], &dummyScore);
    double tSkipPoint = getTimeMs() - t0;

    t0 = getTimeMs();
    for (int i = 0; i < POINT_QUERIES; i++) zsetScore(zset, keys[rand() % N], &dummyScore);
    double tHybridPoint = getTimeMs() - t0;

    // 3. Busca por Intervalo (Range Query - ~1% do domínio)
    double minScore = highTieRate ? 45.0 : 45000.0;
    double maxScore = highTieRate ? 46.0 : 46000.0;
    volatile int totalFound = 0; // volatile evita que o compilador otimize/remova o loop

    t0 = getTimeMs();
    for (int i = 0; i < RANGE_QUERIES; i++) totalFound += htRangeByScore(htOnly, minScore, maxScore);
    double tHashRange = getTimeMs() - t0;

    t0 = getTimeMs();
    for (int i = 0; i < RANGE_QUERIES; i++) totalFound += slRangeByScore(slOnly, minScore, maxScore);
    double tSkipRange = getTimeMs() - t0;

    t0 = getTimeMs();
    for (int i = 0; i < RANGE_QUERIES; i++) totalFound += zsetRangeByScore(zset, minScore, maxScore);
    double tHybridRange = getTimeMs() - t0;

    // Grava linha no CSV
    fprintf(csv, "%s,%d,%zu,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",
        cenario, N, htOnly->collisions,
        tHashInsert, tSkipInsert, tHybridInsert,
        tHashPoint, tSkipPoint, tHybridPoint,
        tHashRange, tSkipRange, tHybridRange);
    // Liberacao de memoria
    freeHashTable(htOnly);
    freeSkipList(slOnly);
    freeZSet(zset);
    for (int i = 0; i < N; i++) free(keys[i]);
    free(keys);
    free(scores);
}

// ============================================================================
// PRINCIPAL
// Define a semente aleatoria fixa (srand(42)) para reprodutibilidade científica, 
// abre o arquivo resultados_benchmark.csv, escreve o cabecalho das colunas e 
// dispara runExperiment para todas as escalas de volume (10 mil a 500 mil) 
// nos cenarios Uniforme e Empates Massivos.
// ============================================================================
int main() {
    srand(42);
    FILE *csv = fopen("resultados_benchmark.csv", "w");
    if (!csv) {
        perror("Erro ao criar arquivo CSV");
        return 1;
    }
    
    // Cabeçalho do CSV
    fprintf(csv, "Cenario,N,Colisoes_Hash,Insert_Hash_ms,Insert_Skip_ms,Insert_Hibrido_ms,Point_Hash_ms,Point_Skip_ms,Point_Hibrido_ms,Range_Hash_ms,Range_Skip_ms,Range_Hibrido_ms\n");
    int volumes[] = {10000, 50000, 100000, 250000, 500000};
    int numVolumes = sizeof(volumes) / sizeof(volumes[0]);
    
    // Executa Bateria 1: Scores Dispersos (Distribuição Uniforme)
    for (int i = 0; i < numVolumes; i++) {
        runExperiment(csv, "Uniforme", volumes[i], 0);
    }
    
    // Executa Bateria 2: Scores com Empates Massivos (Desempate por String na SkipList)
    for (int i = 0; i < numVolumes; i++) {
        runExperiment(csv, "Empates_Massivos", volumes[i], 1);
    }
    fclose(csv);
    printf("\nBenchmark concluido! Dados exportados para 'resultados_benchmark.csv'.\n");
    return 0;
}
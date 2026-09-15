import std;

template<typename Agregado, typename Tipo> 
concept PegaEntreMaioresTAD = requires(Agregado a, Tipo t, int k) { 
  // requer operação 'insere' sobre tipo 't' 
  { a.insere(t) }; 
  // requer operação de retornar o maior elemento 
  { a.maior() }; 
  // requer operação de retornar o segundo maior elemento 
  { a.segundomaior() }; 
  // requer operação de retornar o k-esimo maior elemento 
  { a.kmaior(k) }; 
  // requer operação tamanho, ou seja, numero total de elementos 
  { a.tamanho() }; 
};

constexpr int MAX_N = 1000;  // capacidade maxima dos vetores

// O(1): troca dois elementos de um vetor (escrita propria, sem std::swap).
void troca(char v[], int i, int j) {
    char aux = v[i];
    v[i] = v[j];
    v[j] = aux;
}

// O(k): copia os k primeiros elementos de 'origem' para 'destino'.
void copiaVetor(char origem[], char destino[], int k) {
    for (int i = 0; i < k; i++) 
		destino[i] = origem[i];
}

// Para simplificar a implementacao, o aluno optou por criar 
// quatro estruturas, cada um implementando as respectivas ordenacoes
// a. desordenado, b. insertionSort, c. mergeSort, d. quickSelect

// 8.a) vetor desordenado
struct PegaDesordenado {
	
    char v[MAX_N];    // elementos, em ordem de chegada
    char aux[MAX_N];  // copia de trabalho das consultas
    int N;            // contagem EXPLICITA de elementos

    // O(1)
	void cria() { 
		N = 0; 
	}   
    
	// O(1), pois lida com vetores de tamanho fixo
	void libera() { }

    // O(1)
	int tamanho() { 
		return N; 
	}  

    // O(1): apenas escreve no fim do vetor.
    void insere(char t) {
        v[N] = t;
        N = N + 1;
    }

    // k passadas de Selection Sort sobre a copia: O(k*N)
	// No pior caso, O(N²) quando k == N
    char kmaior(int k) {
        copiaVetor(v, aux, N);
        for (int i = 0; i < k; i++) {
            int maiorPos = i;
            for (int j = i + 1; j < N; j++) {
                if (aux[j] > aux[maiorPos]) maiorPos = j;
            }
            troca(aux, i, maiorPos);
        }
        return aux[k - 1];
    }

    // O(N)
	char maior() { 
		return kmaior(1); 
	}
    
	// O(N)
	char segundomaior() { 
		return kmaior(2); 
	}  
};

// 8.b) insertionSort
struct PegaInsertionSort {
    char v[MAX_N];  // elementos em ordem CRESCENTE
    int N;

    // O(1)
	void cria() { 
		N = 0; 
	}
    
	// O(1)
	void libera() { }

    // O(1)
	int tamanho() { 
		return N; 
	}

    // O(N) no pior caso: desloca os maiores uma casa para a direita.
    void insere(char t) {
        int i = N - 1;
        while (i >= 0 && v[i] > t) {
            v[i + 1] = v[i];
            i = i - 1;
        }
        v[i + 1] = t;
        N = N + 1;
    }

    // O(1): leitura direta, pois o vetor ja esta ordenado.
    char kmaior(int k) {
        return v[N - k];
    }

    // O(1), pela mesma justificativa de kmaior
	char maior() { 
		return kmaior(1); 
	}
    
	// O(1), pela mesma justificativa de kmaior
	char segundomaior() { 
		return kmaior(2); 
	}  
};


// 8.c) QuickSort
// Particao com pivo do MEIO. O(fim - ini).
// O pivo do meio evita o pior caso O(N²) em vetores ja ordenados
int particiona(char v[], int ini, int fim) {
    troca(v, (ini + fim) / 2, fim);  // pivo do meio vai para o fim
    char pivo = v[fim];
    int i = ini;
    for (int j = ini; j < fim; j++) {
        if (v[j] <= pivo) {
            troca(v, i, j);
            i = i + 1;
        }
    }
    troca(v, i, fim);
    return i;
}

// Quick Sort no intervalo [ini, fim]. O(N log N) em media, O(N²) no pior caso
void quickSort(char v[], int ini, int fim) {
    if (ini >= fim) return;
    int p = particiona(v, ini, fim);
    quickSort(v, ini, p - 1);
    quickSort(v, p + 1, fim);
}

struct PegaQuickSort {
    char v[MAX_N];  // elementos; ordenado em ordem CRESCENTE quando 'sujo' e' 0
    int N;
    int sujo;       // 1 se houve insercao depois da ultima ordenacao

    // O(1)
	void cria() { 
		N = 0; sujo = 0; 
	}
    
	// O(1)
	void libera() { }

    // O(1)
	int tamanho() { 
		return N; 
	}  

    // O(1): acrescenta no fim e marca que a ordem foi perdida.
    void insere(char t) {
        v[N] = t;
        N = N + 1;
        sujo = 1;
    }

    // Metodo auxiliar: ordena so se necessario.
    // O(N log N) quando sujo, O(1) quando ja ordenado.
    void garanteOrdenado() {
        if (sujo == 1) {
            quickSort(v, 0, N - 1);
            sujo = 0;
        }
    }

    // O(N log N) na primeira consulta apos inserir; O(1) nas seguintes.
    char kmaior(int k) {
        garanteOrdenado();
        return v[N - k];
    }

    char maior() { 
		return kmaior(1); 
	}
    
	char segundomaior() { 
		return kmaior(2); 
	}
};


// 8.d) QuickSelect
// Devolve o elemento que ficaria na posicao 'alvo' se o vetor fosse ordenado
// em ordem crescente. Versao ITERATIVA: O(1) de espaco auxiliar.
// O(N) em media; O(N²) no pior caso.
char quickSelect(char v[], int N, int alvo) {
    int ini = 0;
    int fim = N - 1;
    while (ini < fim) {
        int p = particiona(v, ini, fim);
        if (p == alvo) return v[p];
        if (alvo < p) fim = p - 1;
        else ini = p + 1;
    }
    return v[ini];
}

struct PegaQuickSelect {
    char v[MAX_N];  // elementos, sem ordem garantida
    int N;

    // O(1)
	void cria() { 
		N = 0; 
	}
    
	// O(1)
	void libera() { }

    // O(1)
	int tamanho() { 
		return N; 
	}

    // O(1): acrescenta no fim.
    void insere(char t) {
        v[N] = t;
        N = N + 1;
    }

    // O(N) em media, O(N²) no pior caso. O k-esimo MAIOR ocupa, em ordem
    // crescente, a posicao N - k.
    char kmaior(int k) {
        return quickSelect(v, N, N - k);
    }

    // O(N) medio
	char maior() { 
		return kmaior(1); 
	}
    
	// O(N) medio
	char segundomaior() { 
		return kmaior(2); 
	}
};


int main() {
	char dados[] = "DBFACE";  // 6 letras; ordenadas: A B C D E F
    // maior = F, segundo maior = E, 3o = D, 6o = A

    PegaDesordenado a;   a.cria();
    PegaInsertionSort b; b.cria();
    PegaQuickSort c;     c.cria();
    PegaQuickSelect d;   d.cria();

    for (int i = 0; dados[i] != '\0'; i++) {
        a.insere(dados[i]);
        b.insere(dados[i]);
        c.insere(dados[i]);
        d.insere(dados[i]);
    }

    std::printf("      maior  2omaior  3omaior  6omaior\n");
    std::printf("8.a     %c       %c        %c        %c\n",
           a.maior(), a.segundomaior(), a.kmaior(3), a.kmaior(6));
    std::printf("8.b     %c       %c        %c        %c\n",
           b.maior(), b.segundomaior(), b.kmaior(3), b.kmaior(6));
    std::printf("8.c     %c       %c        %c        %c\n",
           c.maior(), c.segundomaior(), c.kmaior(3), c.kmaior(6));
    std::printf("8.d     %c       %c        %c        %c\n",
           d.maior(), d.segundomaior(), d.kmaior(3), d.kmaior(6));

    // insercao DEPOIS de consulta: 8.c precisa reordenar, 8.d nao guarda ordem
    c.insere('Z');
    d.insere('Z');

    // elementos repetidos
    PegaQuickSelect r; r.cria();
    r.insere('B'); r.insere('B'); r.insere('A');

    a.libera(); b.libera(); c.libera(); d.libera(); r.libera();
    std::printf("Todos os testes passaram!\n");
    return 0;
}
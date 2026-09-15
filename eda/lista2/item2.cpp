import std;
#include <queue>

// Para resolucao do item 2, o aluno optou por usar a implementacao std::queue
// A estrategia: fila f1 emula a pilha, entao todas as operacoes sao O(1)
// exceto pop, que obriga iterar ate o final de f1 para remover o primeiro
struct Pilha2F {
	std::queue<char> f1; // Fila para 'char'
	std::queue<char> f2; // Fila para 'char'
	char memTopo = '\0';

	// Metodo booleano que executa em O(1), conforme implementacao de std::queue
	bool empty() {
		return f1.empty();
	}

	// Como implementacao usa variavel de memoria do topo, executa em O(1)
	char topo() {
		return memTopo;
	}

    // Metodo que executa em O(1), conforme implementacao de std::queue
	int size() {
		return f1.size();
	}
	
    // Metodo que executa em O(1), conforme implementacao de std::queue
	void push(char c) {
		f1.push(c);
		memTopo = c;
	}
	
	// Metodo que executa em O(N), devido aos lacos de repeticao
	void pop() {
		// Copio todos os elementos de f1 para f2 ate sobrar o ultimo
		// Laco executa em O(N-1) = O(N)
		while(size() > 1) {
			f2.push(f1.front());
			f1.pop();
		}
		// O(1)
		f1.pop();
		// Restauro todos os elementos de volta de f2 para f1 usando o metodo Pilha2F.push()
		// Laco executa em O(N-1) = O(N)
		while(!f2.empty()) {
			push(f2.front());
			f2.pop();
		}
		// Limpando o topo da pilha caso f1 esteja vazia
		// O(1)
		if (empty())
			memTopo = '\0';
	}
};

int main() {
	Pilha2F p;
	p.push('A');
	p.push('B');
	p.push('C');
	
	while(!p.empty()) {
		std::printf("Topo da pilha %c com %d elementos\n", p.topo(), p.size());
		p.pop();
	}
	std::printf("Topo da pilha %c com %d elementos\n", p.topo(), p.size());
	
	return 0;
}
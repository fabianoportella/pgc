import std;
#include <stack>

// Para resolucao do item 3, o aluno optou por usar a implementacao std::stack
// A estrategia: pilha p1 emula a fila, entao todas as operacoes sao O(1)
// exceto pop, que obriga iterar ate o final de f1 para remover o primeiro
struct Fila2P {
	std::stack<char> p1; // Pilha para 'char'
	std::stack<char> p2; // Pilha para 'char'
	char memTopo; // Memoria do valor do topo da fila

	// Metodo booleano que executa em O(1), conforme implementacao de std::stack
	bool empty() {
		return p1.empty();
	}
	
	// Metodo que executa em O(1), conforme implementacao de std::stack
	int size() {
		return p1.size();
	}

	// Como implementacao usa variavel de memoria da frente, executa em O(1)
	char topo() {
		if(!empty())
			return memTopo;
		else
			return '\0';
	}
	
	// Uso a pilha p1 para manter a quantidade atual da Fila2P, executa em O(1)
	void enqueue(char c) {
		if(empty())
			memTopo = c;
		p1.push(c);
	}
	
	// Uso a pilha p2 para retirar todos os elementos de p1 ate chegar no primeiro elemento (frente da fila)
	// Metodo que executa em O(N), devido aos lacos de repeticao
	void dequeue() {
		if (!empty()) {
			// transferindo todos os elementos de p1 para p2 ate chegar no primeiro
   		    // Laco executa em O(N-1) = O(N)
			while(p1.size() > 1) {
				p2.push(p1.top());
				p1.pop();
			}
			// Retiro o primeiro elemento, executa em O(1)
			p1.pop();
			// Restauro os demais elementos armazenados temporariamente em p2
   		    // Laco executa em O(N-1) = O(N)
			while(!p2.empty()) {
				enqueue(p2.top()); // Preciso usar enqueue para atualizar memTopo
				p2.pop();
			}
			// Limpo valor de memTopo se p1 ficar vazia, executa em O(1)
			if (empty())
				memTopo = '\0';
		}
	}
};

int main() {
	Fila2P f;
	if (f.empty())
		std::printf("Fila vazia\n");
	f.enqueue('A');
	f.enqueue('B');
	f.enqueue('C');
	std::printf("Topo da fila f: %c com %d elementos\n", f.topo(), f.size()); // Deve imprimir 'A' e 3
	f.dequeue();
	std::printf("Topo da fila f: %c com %d elementos\n", f.topo(), f.size()); // Deve imprimir 'B' e 2
	f.dequeue();
	std::printf("Topo da fila f: %c com %d elementos\n", f.topo(), f.size()); // Deve imprimir 'C' e 1
	
	return 0;
}
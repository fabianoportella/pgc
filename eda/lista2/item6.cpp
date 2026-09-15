import std;

// A resolucao deste problema envolve uma pilha de memoria
// do menor valor para cada operacao de push. Apesar de dobrar
// o consumo de memoria em funcao de N, a implementacao
// consegue retornar obterMinimo em tempo constante O(1)
struct PilhaMin {
	std::vector<int> pilha;  // Poderia usar std::stack
	std::vector<int> minimo; // Poderia usar std::stack

	// Implementacao constante O(1) retorna topo da pilha
	int topo() {
		if(pilha.empty())  return -2000000000;
        else return pilha.back();
	}
	
	// Implementacao constante O(1) retorna topo da pilha auxiliar
	int topoMin() {
		return minimo.back();
	}

	// Implementacao constante O(1) retorna topo da pilha
	int desempilha() {
		int valor = topo();
		pilha.pop_back();
		minimo.pop_back();
		return valor;
	}
	
	// Implementacao constante O(1) empilha valor nas 2 pilhas
	void empilha(int t) {
        // Condicao inicial
        if (pilha.empty()) {
            minimo.push_back(t);
        } else {
            // Atualiza o valor minimo se for menor que o anterior
            if (t < topoMin()) minimo.push_back(t);
            // Senao, conserva o valor armazenado na pilha auxiliar
            else			minimo.push_back(topoMin());
        }
		pilha.push_back(t);
	}
	
	// Implementacao constante O(1) retorna a memoria do
	// menor valor armazenado na pilha principal atraves
	// da pilha auxiliar minimo
	int obterMinimo() {
		return minimo.back();
	}
};

int main() {
	PilhaMin pilha;
	pilha.empilha(5);
	pilha.empilha(2);
	pilha.empilha(8);
	pilha.empilha(7);
	
	for (int i = 0; i < 4; i++) {
		std::printf("O valor do topo e %d e o minimo e %d\n", pilha.topo(), pilha.obterMinimo());
		pilha.desempilha();
	}
	
	return 0;
}
import std;

// Para a resolucao desta questao, o aluno optou por usar as implementacoes
// std::queue e std::stack do C++23

// O algoritmo executa em tempo total O(N)
void inverteComUmaFila(std::stack<char>* p) { 
    // Somente essa fila e mais espaço auxiliar constante 
    std::queue<char> f; 
    
	// O processo de esvaziar a pilha na fila inverte a string O(N)
	while(p->size() > 0) {
		f.push(p->top());
		p->pop();
	}
	// Precisa restaurar a string na pilha, ja invertida O(N)
	while(f.size() > 0) {
		p->push(f.front());
		f.pop();
	}
} 

// O algoritmo executa em tempo total O(N)
// Realiza a passagem de todo o conteudo de p para as pilhas
// auxiliares e, por fim, de volta na pilha original p
// em O(3N) = O(N)
void inverteComDuasPilhas(std::stack<char>* p) { 
   std::stack<char> p1; // primeira pilha auxiliar 
   std::stack<char> p2; // segunda pilha auxiliar 
   
	// O processo de esvaziar a pilha p em p1 inverte a string O(N)
	while(p->size() > 0) {
		p1.push(p->top());
		p->pop();
	}
	// O processo de esvaziar a pilha p1 em p2 reverte a string O(N)
	while(p1.size() > 0) {
		p2.push(p1.top());
		p1.pop();
	}
	// O processo de esvaziar a pilha p2 em p reverte a string O(N)
	while(p2.size() > 0) {
		p->push(p2.top());
		p2.pop();
	}
} 

// Algoritmo mais trabalhoso, porque usa um elemento pivo para trocar
// a ordem da pilha p
// Como existe lacos de repeticao aninhados (while dentro de for)
// por inducao, percebe-se que o algoritmo executa em O(N²)
void inverteComUmaPilha(std::stack<char>* p) { 
    std::stack<char> p1; // uma pilha auxiliar 
    int N = p->size();
   
    // O processo requer mover os elementos de forma decrescente
	// usando uma variavel pivo
    for (int i = 0; i < N; i++) {
        // 1. Guarda o elemento do topo que queremos posicionar
        char pivo = p->top();
        p->pop();

        // 2. Passa os elementos restantes de p para a auxiliar
        while (p->size() > i) {
            p1.push(p->top());
            p->pop();
        }

        // 3. Coloca o elemento guardado de volta em p
        // Ele vai ficar na sua posição invertida final
        p->push(pivo);

        // 4. Devolve o que estava na auxiliar para p
        while (!p1.empty()) {
            p->push(p1.top());
            p1.pop();
        }
    }
}

void imprimePilha(std::stack<char> p) {
	std::string s;
	s.reserve(p.size());
	while(!p.empty()) {
		s.push_back(p.top());
		p.pop();
	}
	std::string s_invertida(s.rbegin(), s.rend());
    std::printf("Conteudo de p: %s\n", s_invertida.c_str());
}


int main() {
	// 4. Saida: ABC
	std::stack<char> pilha{{'A', 'B', 'C'}};
	imprimePilha(pilha);
	
	// a) Saida: CBA
	inverteComUmaFila(&pilha);
	imprimePilha(pilha);
	
	// b) Saida: ABC
	inverteComDuasPilhas(&pilha);
	imprimePilha(pilha);

	// c) Saida: CBA
	inverteComUmaPilha(&pilha);
	imprimePilha(pilha);
	
	return 0;
}
// Versao inicial do item 1 codificada pelo aluno
// Compilar com g++ -std=c++23 -fmodules --compile-std-module
import std;

// estrutura do no da lista encadeada
struct noLista {
	auto dado;
	noLista *referencia;
};

struct dequeTAD {
       noLista *cabeca;	
	
	// metodo que cria um novo no
	noLista criaNo(auto novoDado) {
		return new no(novoDado, nullptr);
	}
	
	// requer operação de consulta ao elemento 'inicio'
	// como a lista simplesmente encadeada aponta para o inicio, O(1)
	dequeTAD inicio() {
		return cabeca->dado;
	}
	
	// requer operação de consulta ao elemento 'fim'
	// como requer iteracao ate o final, O(N)
	dequeTAD fim() {
		noLista *iter = cabeca;
             while(iter->referencia != nullptr) {
                 iter = iter->referencia;
             }
             return iter.dado;
	}
	
	// requer operação 'insereInicio' sobre tipo char
	// como a lista simplesmente encadeada aponta para o inicio, O(1)
	noLista insereInicio(auto c, noLista inicio) {
		// novoNo eh o inicio da lista
		noLista novoNo = criaNo(c);
		// o novoNo aponta para o antigo inicio
		novoNo->referencia = inicio;
		// novo inicio da lista encadeada
		inicio = novoNo;
		return inicio;
	}
	
	// requer operação 'insereFim' sobre tipo char
	// como requer iteracao ate o final, O(N)
	void insereFim(auto c) {
		noLista *iter = cabeca;
		// enquanto o proximo no existir, avanco na lista
		while (itr->referencia != nullptr) {
			// garanto que estou no final da lista encadeada
			itr = itr->referencia;
		}
		// no eh o final da lista
		no novoNo = criaNo(c);
		// o novo final da lista encadeada
		itr->referencia = novoNo;
	}
	
	// requer operação 'removeInicio' sobre tipo char
	// como a lista simplesmente encadeada aponta para o inicio, O(1)
	void removeInicio(noLista inicio) {
		// variavel temporaria para liberar o no
		no antigoInicio = inicio;
		// a lista passa a ter um novo inicio, se existir proximo elemento
		inicio = inicio->referencia;
		// libero a memoria do no
		delete(antigoInicio);
		// limpo a referencia ao no apagado
		antigoInicio = nullptr;
	}
	
	// requer operação 'removeFim' sobre tipo char
	// como requer iteracao ate o final, O(N)
	void removeFim() {
		noLista *iter = cabeca;
		// variavel necessaria para indicar o no anterior
		no noAnterior = nullptr;
		// enquanto o proximo no existir, avanco na lista
		while (iter->referencia != nullptr) {
			// garanto que estou no final da lista encadeada
			noAnterior = iter;
			iter= iter->referencia;
		}
		// removo o ultimo elemento da lista encadeada
		delete(iter);
		// limpo a referencia da "nova ultima posicao" da lista encadeada
		noAnterior->referencia = nullptr;
	}
};

int main() {
	
	
	
	return 0;
}


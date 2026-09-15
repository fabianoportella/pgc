#include <iostream>
#include <concepts>
#include <stdexcept>

// 1. Definicao do Conceito original do Deque
template<typename Agregado, typename Tipo>
concept DequeTAD = requires(Agregado a, Tipo t) {
    { a.inicio() };
    { a.fim() };
    { a.insereInicio(t) };
    { a.insereFim(t) };
    { a.removeInicio() } -> std::same_as<Tipo>;
    { a.removeFim() } -> std::same_as<Tipo>;
};

// 2. Estrutura do Deque como Lista Duplamente Encadeada (Tipo char fixo)
struct DequeListaEncadeadaChar {
    struct No {
        char valor;
        No* anterior = nullptr;
        No* proximo = nullptr;
        No(char v) : valor(v) {}
    };

    No* head = nullptr; 
    No* tail = nullptr; 
    size_t total_elementos = 0;

    ~DequeListaEncadeadaChar() {
        while (head != nullptr) {
            No* temp = head;
            head = head->proximo;
            delete temp;
        }
    }

    char inicio() const {
        if (head == nullptr) throw std::underflow_error("Deque vazio");
        return head->valor;
    }

    char fim() const {
        if (tail == nullptr) throw std::underflow_error("Deque vazio");
        return tail->valor;
    }

    void insereInicio(char t) {
        No* novo = new No(t);
        if (head == nullptr) {
            head = tail = novo;
        } else {
            novo->proximo = head;
            head->anterior = novo;
            head = novo;
        }
        total_elementos++;
    }

    void insereFim(char t) {
        No* novo = new No(t);
        if (tail == nullptr) {
            head = tail = novo;
        } else {
            novo->anterior = tail;
            tail->proximo = novo;
            tail = novo;
        }
        total_elementos++;
    }

    char removeInicio() {
        if (head == nullptr) throw std::underflow_error("Deque vazio");
        No* temp = head;
        char valor = temp->valor;
        head = head->proximo;
        if (head == nullptr) {
            tail = nullptr; 
        } else {
            head->anterior = nullptr;
        }
        delete temp;
        total_elementos--;
        return valor;
    }

    char removeFim() {
        if (tail == nullptr) throw std::underflow_error("Deque vazio");
        No* temp = tail;
        char valor = temp->valor;
        tail = tail->anterior;
        if (tail == nullptr) {
            head = nullptr; 
        } else {
            tail->proximo = nullptr;
        }
        delete temp;
        total_elementos--;
        return valor;
    }

    bool vazio() const { return total_elementos == 0; }
    size_t tamanho() const { return total_elementos; }
};

static_assert(DequeTAD<DequeListaEncadeadaChar, char>, "A struct nao respeita o conceito DequeTAD!");

// ==========================================
// 3. IMPLEMENTACAO DO SACO (BAG) PARA CHAR
// ==========================================
struct SacoChar {
    // Reutiliza a lista encadeada interna de caracteres
    DequeListaEncadeadaChar lista;

	// Como a ordem dos elementos nao importa em uma estrutura de Saco, 
    // a insercao e feita diretamente no inicio da lista.
    void adiciona(char elemento) {
        lista.insereInicio(elemento);
    }

	// Realiza uma varredura linear partindo do 'head' ate encontrar o elemento 
	// ou atingir o fim da lista encadeada, em complexidade linear O(N)
    bool busca(char elemento) const {
        DequeListaEncadeadaChar::No* atual = lista.head;
        while (atual != nullptr) {
            if (atual->valor == elemento) {
                return true;
            }
            atual = atual->proximo;
        }
        return false;
    }

	// Remove a primeira ocorrencia encontrada do caractere especificado.
	// Como realizar uma busca sequencial, tambem executa em complexidade linear O(N)
    bool remove(char elemento) {
        DequeListaEncadeadaChar::No* atual = lista.head;
        
        while (atual != nullptr) {
            if (atual->valor == elemento) {
                // Caso seja o primeiro elemento (head)
                if (atual == lista.head) {
                    lista.removeInicio();
                    return true;
                }
                // Caso seja o ultimo elemento (tail)
                if (atual == lista.tail) {
                    lista.removeFim();
                    return true;
                }
                
                // Caso esteja no meio da lista duplamente encadeada
                atual->anterior->proximo = atual->proximo;
                atual->proximo->anterior = atual->anterior;
                
                delete atual;
                lista.total_elementos--;
                return true;
            }
            atual = atual->proximo;
        }
        return false; // Elemento nao encontrado
    }

	// Iterador Progressivo (do inicio para o fim) em complexidade O(N)
    template <typename Func>
    void itera(Func acao) const {
        DequeListaEncadeadaChar::No* atual = lista.head;
        while (atual != nullptr) {
            acao(atual->valor);
            atual = atual->proximo;
        }
    }

	// Iterador Regressivo (do fim para o inicio) tambem em complexidade O(N)
    template <typename Func>
    void iteravolta(Func acao) const {
        DequeListaEncadeadaChar::No* atual = lista.tail;
        while (atual != nullptr) {
            acao(atual->valor);
            atual = atual->anterior; // Caminha no sentido inverso utilizando a lista dupla
        }
    }

    size_t tamanho() const { return lista.tamanho(); }
    bool vazio() const { return lista.vazio(); }
};

// 4. Testes das Funcionalidades
int main() {
    SacoChar meuSaco;

    // Adicionando caracteres
    meuSaco.adiciona('A');
    meuSaco.adiciona('B');
    meuSaco.adiciona('C');
    meuSaco.adiciona('B'); // Elemento duplicado permitido

    std::cout << "Tamanho atual: " << meuSaco.tamanho() << "\n";

    // Testando itera() tradicional (Ordem de leitura: C -> B -> A)
    std::cout << "Iterando normalmente (Ida): ";
    meuSaco.itera([](char c) {
        std::cout << "[" << c << "] ";
    });
    std::cout << "\n";

    // Testando iteravolta() reverso (Ordem de leitura: A -> B -> C)
    std::cout << "Iterando em reverso (Volta): ";
    meuSaco.iteravolta([](char c) {
        std::cout << "[" << c << "] ";
    });
    std::cout << "\n";

    // Testando busca e remoção
    std::cout << "Existe 'B'? " << (meuSaco.busca('B') ? "Sim" : "Nao") << "\n";
    
    meuSaco.remove('B'); // Remove apenas uma ocorrência do 'B'
    std::cout << "Apos remover um 'B' (Ida): ";
    meuSaco.itera([](char c) { std::cout << c << " "; });
    std::cout << "\n";

    return 0;
}
#include <iostream>
#include <concepts>
#include <stdexcept>

// 1. Definição do Conceito (C++23)
template<typename Agregado, typename Tipo>
concept DequeTAD = requires(Agregado a, Tipo t) {
    { a.inicio() };
    { a.fim() };
    { a.insereInicio(t) };
    { a.insereFim(t) };
    { a.removeInicio() } -> std::same_as<Tipo>;
    { a.removeFim() } -> std::same_as<Tipo>;
};

// 2. Implementação do Deque como Lista Duplamente Encadeada usando STRUCT
template <typename T>
struct DequeListaEncadeada {
    // Sub-estrutura interna para os nós
    struct No {
        T valor;
        No* anterior = nullptr;
        No* proximo = nullptr;
        No(T v) : valor(v) {}
    };

    // Atributos públicos por padrão em uma struct
    No* head = nullptr; 
    No* tail = nullptr; 
    size_t total_elementos = 0;

    // Destrutor para evitar vazamento de memória
    ~DequeListaEncadeada() {
        while (head != nullptr) {
            No* temp = head;
            head = head->proximo;
            delete temp;
        }
    }

    // Consulta o elemento do início: O(1)
    T inicio() const {
        if (head == nullptr) throw std::underflow_error("Deque vazio");
        return head->valor;
    }

    // Consulta o elemento do fim: O(1)
    T fim() const {
        if (tail == nullptr) throw std::underflow_error("Deque vazio");
        return tail->valor;
    }

    // Insere no início: O(1)
    void insereInicio(T t) {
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

    // Insere no fim: O(1)
    void insereFim(T t) {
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

    // Remove do início e retorna o valor: O(1)
    T removeInicio() {
        if (head == nullptr) throw std::underflow_error("Deque vazio");
        
        No* temp = head;
        T valor = temp->valor;
        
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

    // Remove do fim e retorna o valor: O(1)
    T removeFim() {
        if (tail == nullptr) throw std::underflow_error("Deque vazio");
        
        No* temp = tail;
        T valor = temp->valor;
        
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

// 3. Validação estática em tempo de compilação
static_assert(DequeTAD<DequeListaEncadeada<int>, int>, "A struct nao respeita o conceito DequeTAD!");

int main() {
    DequeListaEncadeada<int> meuDeque;

    // Testando as operações
    meuDeque.insereFim(20);      // [20]
    meuDeque.insereInicio(10);  // [10, 20]
    meuDeque.insereFim(30);      // [10, 20, 30]

    std::cout << "Inicio: " << meuDeque.inicio() << " | Fim: " << meuDeque.fim() << "\n";

    std::cout << "Removido do Inicio: " << meuDeque.removeInicio() << "\n"; 
    std::cout << "Removido do Fim: " << meuDeque.removeFim() << "\n";       
    std::cout << "Novo Inicio: " << meuDeque.inicio() << "\n";               

    return 0;
}
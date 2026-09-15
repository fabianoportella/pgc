import std;
// Item 5.a, executa em O(N) em funcao dos 2 whiles iterando sobre toda a fila
// Usando a pilha como apoio, eh possivel fazer a copia dos valores
// da fila para a pilha e, em seguida, restaurar os valores da pilha
// na proprio fila f passada como parametro
void inverteUsandoPilha(std::queue<char>* f) {
    std::stack<char> p;
   
    // Copiando os valores da fila para a pilha auxiliar em O(N)
    while(!f->empty()) {
        p.push(f->front());
        f->pop();
    }
   
    // Devolvendo os valores para a fila, invertidos pela pilha em O(N)
    while(!p.empty()) {
        f->push(p.top());
        p.pop();
    }
}


// Item 5.b
// Usando duas filas auxiliares
void inverteUsandoFilas(std::queue<char>* f) {
    std::queue<int> f1;
    std::queue<int> f2;
    // Como existem whiles internos O(N), este while executa em O(N²)
    while (!f->empty()) {
        // Passo 1: mova todo o conteudo de f para f1 em O(N)
        while (!f->empty()) {
            f1.push(f->front());
            f->pop();
        }
        // Passo 2: O ultimo elemento movido para f1 e o fim da fila atual.
        // Mantenha este ultimo elemento em f1 e mova o resto para f em O(N).
        while (f1.size() > 1) {
            f->push(f1.front());
            f1.pop();
        }
        // Passo 3: Mova o elemento do fim da fila para f2.
        // Ao longo das iteracoes, f2 coleta a ordem inversa de f em O(1).
        f2.push(f1.front());
        f1.pop();
    }


    // Passo 4: Transfira todo o conteudo da fila auxiliar f2, com o conteudo
    // totalmente invertido, de volta para a fila original f em O(N)
    while (!f2.empty()) {
        f->push(f2.front());
        f2.pop();
    }
}

// Metodo auxiliar para imprimir o conteudo da fila como String em O(N)
void imprimeFila(std::queue<char> f) {
    std::string s;
    s.reserve(f.size());
    while(!f.empty()) {
        s.push_back(f.front());
        f.pop();
    }
    std::printf("Conteudo de f: %s\n", s.c_str());
}


int main() {
    std::queue<char> fila{{ 'A', 'B', 'C', 'D' }};
    imprimeFila(fila);


    inverteUsandoPilha(&fila);
    imprimeFila(fila);
   
    inverteUsandoFilas(&fila);
    imprimeFila(fila);
   
    return 0;
}
import std;
#include <algorithm>

const int Nmin = 3;
const int VALOR_ERRO = -2147483648;
// Operadores matematicos, abre e fecha parenteses nao variam
const char add = '+',
            sub = '-',
            mul  = '*',
            dib   = '/',
			abre = '(',
			fecha = ')';
const std::vector<char> operadores = {add, sub, mul, dib};

// Item 7.a) Pre-condicoes da notacao polonesa reversa:
// 1. parametro tokens contem somente numeros de 1 digito e operadores
// 2. tamanho minimo do parametro tokens = 3 (2 numeros + 1 operador)
// 3. posicao da operacao corrente opera sobre 2 numeros imediatamente anteriores
// Em virtude do unico laco de repeticao for, o algoritmo executa em O(N)
int calculaExpressaoPolonesaReversa(std::vector<char> tokens) {
    const char ZERO = '0';
    int numEsq, numDir, temp,
        resultado = VALOR_ERRO;
    
    if (tokens.size() >= Nmin) {
        // Inicializa a pilha com a notacao polonesa reversa
        std::stack<char> pilhaValores;
        
        for(char token: tokens) {
            // Se o char token nao for operador, guardo na pilha
            if (!std::ranges::contains(operadores, token)) {
                pilhaValores.push(token);
            // Caso contrario, realizo a operacao
            } else {
                // Recupero valores da pilha
                numDir = pilhaValores.top() - ZERO; pilhaValores.pop();
                numEsq = pilhaValores.top() - ZERO; pilhaValores.pop();
                // Realizo a operacao e empilho o resultado como char de volta na pilha
                switch (token) {
                    case add: temp = numEsq + numDir; pilhaValores.push(temp + ZERO); printf("%d + %d = %d\n", numEsq, numDir, temp); break;
                    case sub: temp = numEsq - numDir; pilhaValores.push(temp + ZERO); printf("%d - %d = %d\n", numEsq, numDir, temp); break;
                    case mul: temp = numEsq * numDir; pilhaValores.push(temp + ZERO); printf("%d * %d = %d\n", numEsq, numDir, temp); break;
                    case dib: temp = numEsq / numDir; pilhaValores.push(temp + ZERO); printf("%d / %d = %d\n", numEsq, numDir, temp); break;
                }
            }
        }
        resultado = pilhaValores.top() - ZERO; pilhaValores.pop();
    }
    return resultado;
}

// Retorna a precedência dos operadores: O(1)
int precedencia(char op) {
	int prec = 0;
    if (op == '+' || op == '-') prec = 1;
    if (op == '*' || op == '/') prec = 2;
    return prec;
}

// Item 7.b Executa em O(N) pelo laco for
// Codificado conforme algoritmo de Shunting-yard (Gemini) para converter expressões infixas para posfixas
// Apesar da existencia de 2 whiles internos ao laco for, eles operam exclusivamente sobre a variavel
// de apoio pilha, que armazena abre parenteses e operadores em ordem de precedencia
void polonesa(char expressao[], int N, char saida_polonesa[]) {
    std::stack<char> pilha;
	
	if (sizeof(expressao) >= Nmin) {
        for (int i = 0, j = 0; i < N; i++) {
			char c = expressao[i];
			// Se for um numero, acrescenta a saida_polonesa em O(1)
			if (isalnum(c)) {
				saida_polonesa[j] = c;
				j++;
			// Se for um abre parenteses, empilha em O(1)
			} else if (abre == c) {
				pilha.push(abre);
			// Se for um fecha parenteses, desempilha ate encontrar um abre parenteses
			// Como a premissa e manipular uma expressao infixa bem formada a quantidade
			// de parenteses nao modifica a complexidade do algoritmo O(N)
			} else if (fecha == c) {
				while (!pilha.empty() && abre != pilha.top()) {
					saida_polonesa[j] = pilha.top();
					pilha.pop();
					j++;
				}
				if(!pilha.empty()) pilha.pop(); // Remove o '(' da pilha
			// Se for um operador, verifica se existe outros de precedencia maior
			// para armazenar antes do operador atual
			} else {
				while(!pilha.empty() && precedencia(pilha.top()) >= precedencia(c)) {
					saida_polonesa[j] = pilha.top();
					pilha.pop();
					j++;
				}
				pilha.push(c);
			}
		}
	}
}

int main() {
	std::printf("O resultado da expresao 33+211/-* = %d\n", calculaExpressaoPolonesaReversa({'3', '3', '+', '2', '1', '1', '/', '-', '*'}));
	char expressao[] = {'(','(','A','+','B',')','*','(','C','-','(','F','/','D',')',')',')','\0'};
	int tamanho = sizeof(expressao);
    char expressaoPolonesa[tamanho] = {};
	polonesa(expressao, tamanho, expressaoPolonesa);
	std::printf("A conversao de %s em NPR: %s\n", expressao, expressaoPolonesa);
	return 0;
}
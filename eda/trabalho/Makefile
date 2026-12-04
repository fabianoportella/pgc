# Compilador e flags de otimizacao (semelhante ao Redis)
CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11

# Nome base do arquivo fonte e do executavel
SRC = benchmark_zset_csv.c
BASE_TARGET = benchmark_zset

# Deteccao automatica do Sistema Operacional (Windows vs Linux/macOS)
ifeq ($(OS),Windows_NT)
    TARGET = $(BASE_TARGET).exe
    # Verifica se esta rodando via CMD nativo do Windows ou via Bash (Git Bash / MSYS2)
    ifeq ($(SHELL),sh.exe)
        RM = del /Q /F
        RUN = $(TARGET)
        CLEAN_CSV = del /Q /F resultados_benchmark.csv 2>nul || exit 0
    else
        RM = rm -f
        RUN = ./$(TARGET)
        CLEAN_CSV = rm -f resultados_benchmark.csv
    endif
else
    TARGET = $(BASE_TARGET)
    RM = rm -f
    RUN = ./$(TARGET)
    CLEAN_CSV = rm -f resultados_benchmark.csv
endif

# Regra padrao: compila o executavel
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
	@echo Compilacao concluida com sucesso: $(TARGET)

# Regra para compilar e executar o benchmark imediatamente
run: $(TARGET)
	$(RUN)

# Regra de limpeza (remove o executavel e o CSV gerado)
clean:
	$(RM) $(TARGET)
	$(CLEAN_CSV)
	@echo Arquivos temporarios e binarios removidos.

.PHONY: all run clean

CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11

FONTES = fila.c fila_prioridade.c lista.c votacao.c consultas.c
HEADERS = fila.h fila_prioridade.h lista.h votacao.h consultas.h

EXECUTAVEL = sistema_votacao
BIBLIOTECA = libvotacao.so

.PHONY: all run test web clean

# Compila o programa e a biblioteca dinamica
all: $(EXECUTAVEL) $(BIBLIOTECA)

# Compila a aplicacao no terminal
$(EXECUTAVEL): main.c $(FONTES) $(HEADERS)
	$(CC) $(CFLAGS) main.c $(FONTES) -o $(EXECUTAVEL)

# Compila a biblioteca para integracao com Python
$(BIBLIOTECA): $(FONTES) $(HEADERS)
	$(CC) $(CFLAGS) -shared -fPIC $(FONTES) -o $(BIBLIOTECA)

# Executa o sistema no terminal
run: $(EXECUTAVEL)
	./$(EXECUTAVEL)

# Compila e executa os testes automatizados
test:
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined testes.c $(FONTES) -o testes
	ASAN_OPTIONS=detect_leaks=1 ./testes

# Executa a aplicacao web
web: $(BIBLIOTECA)
	python3 app.py

# Remove os arquivos compilados
clean:
	rm -f $(EXECUTAVEL) $(BIBLIOTECA) testes *.o
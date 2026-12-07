#ifndef FILA_H
#define FILA_H

// Dados de cada eleitor
typedef struct {
    int id;
    char nome[100];
    int idade;
    int prioridade;
} Eleitor;

// No da fila encadeada
typedef struct NoFila {
    Eleitor eleitor;
    struct NoFila *proximo;
} NoFila;

// Estrutura de controle da fila
typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

// Prototipos das funcoes
Fila *criar_fila(void);

int fila_vazia(const Fila *fila);

int enfileirar(Fila *fila, Eleitor eleitor);

int desenfileirar(Fila *fila, Eleitor *eleitor);

int consultar_inicio(const Fila *fila, Eleitor *eleitor);

void exibir_fila(const Fila *fila);

void liberar_fila(Fila *fila);

#endif
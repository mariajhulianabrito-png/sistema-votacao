#ifndef FILA_PRIORIDADE_H
#define FILA_PRIORIDADE_H

#include "fila.h"

// Niveis de prioridade
#define PRIORIDADE_COMUM 0
#define PRIORIDADE_PREFERENCIAL 1
#define PRIORIDADE_ESPECIAL 2

// No da fila de prioridade
typedef struct NoPrioridade {
    Eleitor eleitor;
    struct NoPrioridade *proximo;
} NoPrioridade;

// Estrutura de controle
typedef struct {
    NoPrioridade *inicio;
    int tamanho;
} FilaPrioridade;

// Prototipos das funcoes
FilaPrioridade *criar_fila_prioridade(void);

int fila_prioridade_vazia(const FilaPrioridade *fila);

int inserir_prioridade(FilaPrioridade *fila, Eleitor eleitor);

int remover_prioridade(FilaPrioridade *fila, Eleitor *eleitor);

int consultar_prioridade(const FilaPrioridade *fila, Eleitor *eleitor);

void exibir_fila_prioridade(const FilaPrioridade *fila);

void liberar_fila_prioridade(FilaPrioridade *fila);

#endif
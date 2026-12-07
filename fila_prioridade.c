#include <stdio.h>
#include <stdlib.h>
#include "fila_prioridade.h"

// Cria uma fila de prioridade dinamicamente
FilaPrioridade *criar_fila_prioridade(void) {
    FilaPrioridade *fila = malloc(sizeof(FilaPrioridade));

    if (fila == NULL) {
        return NULL;
    }

    fila->inicio = NULL;
    fila->tamanho = 0;

    return fila;
}

// Verifica se a fila esta vazia
int fila_prioridade_vazia(const FilaPrioridade *fila) {
    return fila == NULL || fila->inicio == NULL;
}

// Insere respeitando a prioridade e a ordem de chegada
int inserir_prioridade(FilaPrioridade *fila, Eleitor eleitor) {
    if (fila == NULL) {
        return 0;
    }

    if (eleitor.prioridade != PRIORIDADE_PREFERENCIAL &&
        eleitor.prioridade != PRIORIDADE_ESPECIAL) {
        return 0;
    }

    NoPrioridade *novo = malloc(sizeof(NoPrioridade));

    if (novo == NULL) {
        return 0;
    }

    novo->eleitor = eleitor;
    novo->proximo = NULL;

    // Insercao no inicio
    if (fila->inicio == NULL ||
        eleitor.prioridade > fila->inicio->eleitor.prioridade) {

        novo->proximo = fila->inicio;
        fila->inicio = novo;

    } else {

        NoPrioridade *atual = fila->inicio;

        // Busca a posicao correta
        while (atual->proximo != NULL &&
               atual->proximo->eleitor.prioridade >= eleitor.prioridade) {

            atual = atual->proximo;
        }

        novo->proximo = atual->proximo;
        atual->proximo = novo;
    }

    fila->tamanho++;

    return 1;
}

// Remove o eleitor com maior prioridade
int remover_prioridade(FilaPrioridade *fila, Eleitor *eleitor) {
    if (fila_prioridade_vazia(fila) || eleitor == NULL) {
        return 0;
    }

    NoPrioridade *removido = fila->inicio;

    *eleitor = removido->eleitor;

    fila->inicio = removido->proximo;

    free(removido);

    fila->tamanho--;

    return 1;
}

// Consulta o proximo eleitor sem remover
int consultar_prioridade(const FilaPrioridade *fila, Eleitor *eleitor) {
    if (fila_prioridade_vazia(fila) || eleitor == NULL) {
        return 0;
    }

    *eleitor = fila->inicio->eleitor;

    return 1;
}

// Exibe os eleitores em ordem de prioridade
void exibir_fila_prioridade(const FilaPrioridade *fila) {
    if (fila_prioridade_vazia(fila)) {
        printf("Fila de prioridade vazia.\n");
        return;
    }

    const NoPrioridade *atual = fila->inicio;

    printf("\n--- FILA DE PRIORIDADE ---\n");

    while (atual != NULL) {

        printf("ID: %d | Nome: %s | Idade: %d | Prioridade: %d\n",
               atual->eleitor.id,
               atual->eleitor.nome,
               atual->eleitor.idade,
               atual->eleitor.prioridade);

        atual = atual->proximo;
    }

    printf("Total na fila: %d\n", fila->tamanho);
}

// Libera toda a memoria utilizada
void liberar_fila_prioridade(FilaPrioridade *fila) {
    if (fila == NULL) {
        return;
    }

    Eleitor eleitor;

    while (!fila_prioridade_vazia(fila)) {
        remover_prioridade(fila, &eleitor);
    }

    free(fila);
}
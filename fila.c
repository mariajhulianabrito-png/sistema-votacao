#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

// Cria uma fila dinamicamente
Fila *criar_fila(void) {
    Fila *fila = malloc(sizeof(Fila));

    if (fila == NULL) {
        return NULL;
    }

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;

    return fila;
}

// Verifica se a fila esta vazia
int fila_vazia(const Fila *fila) {
    return fila == NULL || fila->inicio == NULL;
}

// Insere um eleitor no final da fila
int enfileirar(Fila *fila, Eleitor eleitor) {
    if (fila == NULL) {
        return 0;
    }

    NoFila *novo = malloc(sizeof(NoFila));

    if (novo == NULL) {
        return 0;
    }

    novo->eleitor = eleitor;
    novo->proximo = NULL;

    if (fila_vazia(fila)) {
        fila->inicio = novo;
    } else {
        fila->fim->proximo = novo;
    }

    fila->fim = novo;
    fila->tamanho++;

    return 1;
}

// Remove o primeiro eleitor da fila
int desenfileirar(Fila *fila, Eleitor *eleitor) {
    if (fila_vazia(fila) || eleitor == NULL) {
        return 0;
    }

    NoFila *removido = fila->inicio;

    *eleitor = removido->eleitor;

    fila->inicio = removido->proximo;

    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    free(removido);
    fila->tamanho--;

    return 1;
}

// Consulta o primeiro eleitor sem remover
int consultar_inicio(const Fila *fila, Eleitor *eleitor) {
    if (fila_vazia(fila) || eleitor == NULL) {
        return 0;
    }

    *eleitor = fila->inicio->eleitor;

    return 1;
}

// Exibe todos os eleitores da fila
void exibir_fila(const Fila *fila) {
    if (fila_vazia(fila)) {
        printf("Fila vazia.\n");
        return;
    }

    const NoFila *atual = fila->inicio;

    printf("\n--- FILA COMUM ---\n");

    while (atual != NULL) {
        printf("ID: %d | Nome: %s | Idade: %d\n",
               atual->eleitor.id,
               atual->eleitor.nome,
               atual->eleitor.idade);

        atual = atual->proximo;
    }

    printf("Total na fila: %d\n", fila->tamanho);
}

// Libera toda a memoria utilizada pela fila
void liberar_fila(Fila *fila) {
    if (fila == NULL) {
        return;
    }

    Eleitor eleitor;

    while (!fila_vazia(fila)) {
        desenfileirar(fila, &eleitor);
    }

    free(fila);
}
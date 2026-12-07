#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

// Cria uma lista dinamicamente
ListaCandidatos *criar_lista(void) {
    ListaCandidatos *lista = malloc(sizeof(ListaCandidatos));

    if (lista == NULL) {
        return NULL;
    }

    lista->inicio = NULL;
    lista->tamanho = 0;

    return lista;
}

// Verifica se a lista esta vazia
int lista_vazia(const ListaCandidatos *lista) {
    return lista == NULL || lista->inicio == NULL;
}

// Busca um candidato pelo numero
NoCandidato *buscar_candidato(
    const ListaCandidatos *lista, int numero
) {
    if (lista == NULL) {
        return NULL;
    }

    NoCandidato *atual = lista->inicio;

    while (atual != NULL) {
        if (atual->candidato.numero == numero) {
            return atual;
        }

        atual = atual->proximo;
    }

    return NULL;
}

// Verifica qual candidato deve aparecer primeiro
static int vem_antes(Candidato a, Candidato b) {
    if (a.votos != b.votos) {
        return a.votos > b.votos;
    }

    return a.numero < b.numero;
}

// Insere um no na posicao correta do ranking
static void inserir_ordenado(
    ListaCandidatos *lista, NoCandidato *novo
) {
    if (lista->inicio == NULL ||
        vem_antes(novo->candidato, lista->inicio->candidato)) {

        novo->proximo = lista->inicio;
        lista->inicio = novo;

        return;
    }

    NoCandidato *atual = lista->inicio;

    while (atual->proximo != NULL &&
           !vem_antes(novo->candidato,
                      atual->proximo->candidato)) {

        atual = atual->proximo;
    }

    novo->proximo = atual->proximo;
    atual->proximo = novo;
}

// Cadastra um novo candidato
int inserir_candidato(
    ListaCandidatos *lista, Candidato candidato
) {
    if (lista == NULL || candidato.numero <= 0) {
        return 0;
    }

    // Impede numeros duplicados
    if (buscar_candidato(lista, candidato.numero) != NULL) {
        return 0;
    }

    NoCandidato *novo = malloc(sizeof(NoCandidato));

    if (novo == NULL) {
        return 0;
    }

    candidato.votos = 0;

    novo->candidato = candidato;
    novo->proximo = NULL;

    inserir_ordenado(lista, novo);

    lista->tamanho++;

    return 1;
}

// Remove um candidato pelo numero
int remover_candidato(
    ListaCandidatos *lista, int numero
) {
    if (lista_vazia(lista)) {
        return 0;
    }

    NoCandidato *atual = lista->inicio;
    NoCandidato *anterior = NULL;

    while (atual != NULL &&
           atual->candidato.numero != numero) {

        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        return 0;
    }

    // Nao permite remover candidatos que receberam votos
    if (atual->candidato.votos > 0) {
        return 0;
    }

    if (anterior == NULL) {
        lista->inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);

    lista->tamanho--;

    return 1;
}

// Reorganiza a lista de acordo com os votos
void ordenar_lista(ListaCandidatos *lista) {
    if (lista_vazia(lista)) {
        return;
    }

    NoCandidato *atual = lista->inicio;

    lista->inicio = NULL;

    while (atual != NULL) {
        NoCandidato *proximo = atual->proximo;

        atual->proximo = NULL;

        inserir_ordenado(lista, atual);

        atual = proximo;
    }
}

// Registra um voto e atualiza a posicao do candidato
int registrar_voto(
    ListaCandidatos *lista, int numero
) {
    if (lista_vazia(lista)) {
        return 0;
    }

    NoCandidato *atual = lista->inicio;
    NoCandidato *anterior = NULL;

    // Localiza o candidato
    while (atual != NULL &&
           atual->candidato.numero != numero) {

        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        return 0;
    }

    // Retira o no da sua posicao atual
    if (anterior == NULL) {
        lista->inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    // Incrementa a quantidade de votos
    atual->candidato.votos++;

    atual->proximo = NULL;

    // Reinsere o no na posicao correta
    inserir_ordenado(lista, atual);

    return 1;
}

// Calcula o total de votos validos
int total_votos(const ListaCandidatos *lista) {
    if (lista == NULL) {
        return 0;
    }

    int total = 0;

    const NoCandidato *atual = lista->inicio;

    while (atual != NULL) {
        total += atual->candidato.votos;
        atual = atual->proximo;
    }

    return total;
}

// Exibe o ranking atualizado
void exibir_ranking(const ListaCandidatos *lista) {
    if (lista_vazia(lista)) {
        printf("Nenhum candidato cadastrado.\n");
        return;
    }

    int total = total_votos(lista);
    int posicao = 1;

    const NoCandidato *atual = lista->inicio;

    printf("\n===== APURACAO EM TEMPO REAL =====\n");

    while (atual != NULL) {
        float percentual = 0.0f;

        if (total > 0) {
            percentual =
                (100.0f * atual->candidato.votos) / total;
        }

        printf("\n%d lugar\n", posicao);
        printf("Numero: %d\n", atual->candidato.numero);
        printf("Nome: %s\n", atual->candidato.nome);
        printf("Partido: %s\n", atual->candidato.partido);
        printf("Votos: %d\n", atual->candidato.votos);
        printf("Percentual: %.2f%%\n", percentual);

        atual = atual->proximo;
        posicao++;
    }

    printf("\nTotal de votos validos: %d\n", total);
}

// Libera toda a memoria da lista
void liberar_lista(ListaCandidatos *lista) {
    if (lista == NULL) {
        return;
    }

    NoCandidato *atual = lista->inicio;

    while (atual != NULL) {
        NoCandidato *proximo = atual->proximo;

        free(atual);

        atual = proximo;
    }

    free(lista);
}
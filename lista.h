#ifndef LISTA_H
#define LISTA_H

// Dados de cada candidato
typedef struct {
    int numero;
    char nome[100];
    char partido[50];
    int votos;
} Candidato;

// No da lista encadeada
typedef struct NoCandidato {
    Candidato candidato;
    struct NoCandidato *proximo;
} NoCandidato;

// Estrutura de controle da lista
typedef struct {
    NoCandidato *inicio;
    int tamanho;
} ListaCandidatos;

// Prototipos das funcoes
ListaCandidatos *criar_lista(void);

int lista_vazia(const ListaCandidatos *lista);

int inserir_candidato(ListaCandidatos *lista, Candidato candidato);

int remover_candidato(ListaCandidatos *lista, int numero);

NoCandidato *buscar_candidato(const ListaCandidatos *lista, int numero);

int registrar_voto(ListaCandidatos *lista, int numero);

void ordenar_lista(ListaCandidatos *lista);

int total_votos(const ListaCandidatos *lista);

void exibir_ranking(const ListaCandidatos *lista);

void liberar_lista(ListaCandidatos *lista);

#endif
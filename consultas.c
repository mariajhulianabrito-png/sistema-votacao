#include <stddef.h>
#include "consultas.h"

// Retorna o estado atual da eleicao
int obter_estado(const SistemaVotacao *sistema) {
    return sistema ? sistema->estado : -1;
}

// Retorna o total de eleitores cadastrados
int obter_total_eleitores(const SistemaVotacao *sistema) {
    return sistema ? sistema->total_eleitores : 0;
}

// Retorna o total de eleitores que votaram
int obter_total_votantes(const SistemaVotacao *sistema) {
    return sistema ? sistema->total_votantes : 0;
}

// Retorna os votos em branco
int obter_votos_brancos(const SistemaVotacao *sistema) {
    return sistema ? sistema->votos_brancos : 0;
}

// Retorna os votos nulos
int obter_votos_nulos(const SistemaVotacao *sistema) {
    return sistema ? sistema->votos_nulos : 0;
}

// Retorna os votos validos
int obter_votos_validos(const SistemaVotacao *sistema) {

    if (sistema == NULL) {
        return 0;
    }

    return total_votos(sistema->candidatos);
}

// Verifica se a cabine esta ocupada
int obter_cabine_ocupada(const SistemaVotacao *sistema) {
    return sistema ? sistema->cabine_ocupada : 0;
}

// Retorna o nome do eleitor autorizado
const char *obter_eleitor_atual(
    const SistemaVotacao *sistema
) {
    if (sistema == NULL || !sistema->cabine_ocupada) {
        return "";
    }

    return sistema->eleitor_atual.nome;
}

// Quantidade de eleitores na fila comum
int obter_tamanho_fila_comum(
    const SistemaVotacao *sistema
) {
    if (sistema == NULL || sistema->fila_comum == NULL) {
        return 0;
    }

    return sistema->fila_comum->tamanho;
}

// Quantidade de eleitores na fila prioritaria
int obter_tamanho_fila_prioritaria(
    const SistemaVotacao *sistema
) {
    if (sistema == NULL ||
        sistema->fila_prioritaria == NULL) {

        return 0;
    }

    return sistema->fila_prioritaria->tamanho;
}

// Retorna a quantidade de candidatos
int obter_total_candidatos(
    const SistemaVotacao *sistema
) {
    if (sistema == NULL || sistema->candidatos == NULL) {
        return 0;
    }

    return sistema->candidatos->tamanho;
}

// Percorre a lista encadeada ate uma posicao
static const NoCandidato *buscar_por_posicao(
    const SistemaVotacao *sistema,
    int posicao
) {
    if (sistema == NULL ||
        sistema->candidatos == NULL ||
        posicao < 0) {

        return NULL;
    }

    const NoCandidato *atual =
        sistema->candidatos->inicio;

    int indice = 0;

    while (atual != NULL) {

        if (indice == posicao) {
            return atual;
        }

        atual = atual->proximo;
        indice++;
    }

    return NULL;
}

// Retorna o numero do candidato
int obter_numero_candidato(
    const SistemaVotacao *sistema,
    int posicao
) {
    const NoCandidato *no =
        buscar_por_posicao(sistema, posicao);

    return no ? no->candidato.numero : -1;
}

// Retorna o nome do candidato
const char *obter_nome_candidato(
    const SistemaVotacao *sistema,
    int posicao
) {
    const NoCandidato *no =
        buscar_por_posicao(sistema, posicao);

    return no ? no->candidato.nome : "";
}

// Retorna o partido do candidato
const char *obter_partido_candidato(
    const SistemaVotacao *sistema,
    int posicao
) {
    const NoCandidato *no =
        buscar_por_posicao(sistema, posicao);

    return no ? no->candidato.partido : "";
}

// Retorna a quantidade de votos do candidato
int obter_votos_candidato(
    const SistemaVotacao *sistema,
    int posicao
) {
    const NoCandidato *no =
        buscar_por_posicao(sistema, posicao);

    return no ? no->candidato.votos : -1;
}
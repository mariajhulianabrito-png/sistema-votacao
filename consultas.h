#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "votacao.h"

// Consultas gerais
int obter_estado(const SistemaVotacao *sistema);
int obter_total_eleitores(const SistemaVotacao *sistema);
int obter_total_votantes(const SistemaVotacao *sistema);
int obter_votos_brancos(const SistemaVotacao *sistema);
int obter_votos_nulos(const SistemaVotacao *sistema);
int obter_votos_validos(const SistemaVotacao *sistema);

// Consultas da cabine
int obter_cabine_ocupada(const SistemaVotacao *sistema);
const char *obter_eleitor_atual(const SistemaVotacao *sistema);

// Consultas das filas
int obter_tamanho_fila_comum(const SistemaVotacao *sistema);
int obter_tamanho_fila_prioritaria(const SistemaVotacao *sistema);

// Consultas dos candidatos
int obter_total_candidatos(const SistemaVotacao *sistema);

int obter_numero_candidato(
    const SistemaVotacao *sistema, int posicao
);

const char *obter_nome_candidato(
    const SistemaVotacao *sistema, int posicao
);

const char *obter_partido_candidato(
    const SistemaVotacao *sistema, int posicao
);

int obter_votos_candidato(
    const SistemaVotacao *sistema, int posicao
);

#endif
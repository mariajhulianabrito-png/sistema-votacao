#ifndef VOTACAO_H
#define VOTACAO_H

#include "fila.h"
#include "fila_prioridade.h"
#include "lista.h"

// Codigos especiais de votacao
#define VOTO_BRANCO 0
#define VOTO_NULO -1

// Estados da eleicao
#define PREPARACAO 0
#define EM_ANDAMENTO 1
#define ENCERRADA 2

// Registro de eleitores cadastrados
typedef struct RegistroEleitor {
    int id;
    int votou;
    struct RegistroEleitor *proximo;
} RegistroEleitor;

// Estrutura principal do sistema
typedef struct {
    Fila *fila_comum;
    FilaPrioridade *fila_prioritaria;
    ListaCandidatos *candidatos;

    RegistroEleitor *registros;

    Eleitor eleitor_atual;

    int cabine_ocupada;
    int estado;

    int votos_brancos;
    int votos_nulos;
    int total_eleitores;
    int total_votantes;

} SistemaVotacao;

// Inicializacao do sistema
SistemaVotacao *criar_sistema(void);

// Cadastro
int cadastrar_eleitor(
    SistemaVotacao *sistema,
    int id,
    const char *nome,
    int idade,
    int preferencial
);

int cadastrar_candidato(
    SistemaVotacao *sistema,
    int numero,
    const char *nome,
    const char *partido
);

// Controle da eleicao
int iniciar_eleicao(SistemaVotacao *sistema);

int chamar_proximo_eleitor(SistemaVotacao *sistema);

int computar_voto(SistemaVotacao *sistema, int numero);

int encerrar_eleicao(SistemaVotacao *sistema);

// Consultas
int calcular_prioridade(int idade, int preferencial);

int eleitor_cadastrado(
    const SistemaVotacao *sistema, int id
);

int quantidade_espera(const SistemaVotacao *sistema);

void exibir_resultados(const SistemaVotacao *sistema);

// Liberacao de memoria
void liberar_sistema(SistemaVotacao *sistema);

#endif
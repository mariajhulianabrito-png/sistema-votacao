#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "votacao.h"

// Inicializa o sistema de votacao
SistemaVotacao *criar_sistema(void) {

    SistemaVotacao *sistema =
        calloc(1, sizeof(SistemaVotacao));

    if (sistema == NULL) {
        return NULL;
    }

    sistema->fila_comum = criar_fila();

    sistema->fila_prioritaria =
        criar_fila_prioridade();

    sistema->candidatos = criar_lista();

    if (sistema->fila_comum == NULL ||
        sistema->fila_prioritaria == NULL ||
        sistema->candidatos == NULL) {

        liberar_sistema(sistema);
        return NULL;
    }

    sistema->estado = PREPARACAO;

    return sistema;
}

// Determina a prioridade do eleitor
int calcular_prioridade(int idade, int preferencial) {

    if (idade >= 80) {
        return PRIORIDADE_ESPECIAL;
    }

    if (idade >= 60 || preferencial) {
        return PRIORIDADE_PREFERENCIAL;
    }

    return PRIORIDADE_COMUM;
}

// Busca o registro de um eleitor
static RegistroEleitor *buscar_registro(
    const SistemaVotacao *sistema, int id
) {
    if (sistema == NULL) {
        return NULL;
    }

    RegistroEleitor *atual = sistema->registros;

    while (atual != NULL) {

        if (atual->id == id) {
            return atual;
        }

        atual = atual->proximo;
    }

    return NULL;
}

// Verifica se o eleitor ja foi cadastrado
int eleitor_cadastrado(
    const SistemaVotacao *sistema, int id
) {
    return buscar_registro(sistema, id) != NULL;
}

// Cadastra e direciona o eleitor para sua fila
int cadastrar_eleitor(
    SistemaVotacao *sistema,
    int id,
    const char *nome,
    int idade,
    int preferencial
) {
    if (sistema == NULL ||
        sistema->estado == ENCERRADA ||
        id <= 0 ||
        idade < 16 ||
        idade > 130 ||
        nome == NULL ||
        nome[0] == '\0' ||
        strlen(nome) >= 100) {

        return 0;
    }

    // Impede cadastro duplicado
    if (eleitor_cadastrado(sistema, id)) {
        return 0;
    }

    Eleitor eleitor = {0};

    eleitor.id = id;
    eleitor.idade = idade;

    snprintf(
        eleitor.nome,
        sizeof(eleitor.nome),
        "%s",
        nome
    );

    eleitor.prioridade =
        calcular_prioridade(idade, preferencial);

    RegistroEleitor *registro =
        malloc(sizeof(RegistroEleitor));

    if (registro == NULL) {
        return 0;
    }

    registro->id = id;
    registro->votou = 0;

    int sucesso;

    // Escolhe a fila correta
    if (eleitor.prioridade == PRIORIDADE_COMUM) {

        sucesso = enfileirar(
            sistema->fila_comum, eleitor
        );

    } else {

        sucesso = inserir_prioridade(
            sistema->fila_prioritaria, eleitor
        );
    }

    if (!sucesso) {
        free(registro);
        return 0;
    }

    // Adiciona o registro na lista de eleitores
    registro->proximo = sistema->registros;
    sistema->registros = registro;

    sistema->total_eleitores++;

    return 1;
}

// Cadastra um candidato antes da eleicao
int cadastrar_candidato(
    SistemaVotacao *sistema,
    int numero,
    const char *nome,
    const char *partido
) {
    if (sistema == NULL ||
        sistema->estado != PREPARACAO ||
        numero < 10 ||
        numero > 99 ||
        nome == NULL ||
        partido == NULL ||
        nome[0] == '\0' ||
        partido[0] == '\0' ||
        strlen(nome) >= 100 ||
        strlen(partido) >= 50) {

        return 0;
    }

    Candidato candidato = {0};

    candidato.numero = numero;

    snprintf(
        candidato.nome,
        sizeof(candidato.nome),
        "%s",
        nome
    );

    snprintf(
        candidato.partido,
        sizeof(candidato.partido),
        "%s",
        partido
    );

    candidato.votos = 0;

    return inserir_candidato(
        sistema->candidatos, candidato
    );
}

// Inicia oficialmente a simulacao eleitoral
int iniciar_eleicao(SistemaVotacao *sistema) {

    if (sistema == NULL ||
        sistema->estado != PREPARACAO ||
        lista_vazia(sistema->candidatos)) {

        return 0;
    }

    sistema->estado = EM_ANDAMENTO;

    return 1;
}

// Chama o proximo eleitor para a cabine
int chamar_proximo_eleitor(SistemaVotacao *sistema) {

    if (sistema == NULL ||
        sistema->estado != EM_ANDAMENTO ||
        sistema->cabine_ocupada) {

        return 0;
    }

    int sucesso = 0;

    // Atende primeiro a fila prioritaria
    if (!fila_prioridade_vazia(
            sistema->fila_prioritaria)) {

        sucesso = remover_prioridade(
            sistema->fila_prioritaria,
            &sistema->eleitor_atual
        );

    } else if (!fila_vazia(sistema->fila_comum)) {

        sucesso = desenfileirar(
            sistema->fila_comum,
            &sistema->eleitor_atual
        );
    }

    if (sucesso) {
        sistema->cabine_ocupada = 1;
    }

    return sucesso;
}

// Registra o voto do eleitor atual
int computar_voto(
    SistemaVotacao *sistema, int numero
) {
    if (sistema == NULL ||
        sistema->estado != EM_ANDAMENTO ||
        !sistema->cabine_ocupada) {

        return 0;
    }

    RegistroEleitor *registro = buscar_registro(
        sistema,
        sistema->eleitor_atual.id
    );

    if (registro == NULL || registro->votou) {
        return 0;
    }

    // Classifica e contabiliza o voto
    if (numero == VOTO_BRANCO) {

        sistema->votos_brancos++;

    } else if (numero == VOTO_NULO) {

        sistema->votos_nulos++;

    } else if (numero >= 10 && numero <= 99) {

        if (!registrar_voto(
                sistema->candidatos, numero)) {

            sistema->votos_nulos++;
        }

    } else {

        return 0;
    }

    // Registra apenas que o eleitor votou
    registro->votou = 1;

    sistema->total_votantes++;

    // Libera a cabine
    sistema->cabine_ocupada = 0;

    memset(
        &sistema->eleitor_atual,
        0,
        sizeof(Eleitor)
    );

    return 1;
}

// Retorna a quantidade de eleitores aguardando
int quantidade_espera(
    const SistemaVotacao *sistema
) {
    if (sistema == NULL) {
        return 0;
    }

    return sistema->fila_comum->tamanho +
           sistema->fila_prioritaria->tamanho;
}

// Encerra a eleicao
int encerrar_eleicao(SistemaVotacao *sistema) {

    if (sistema == NULL ||
        sistema->estado != EM_ANDAMENTO ||
        sistema->cabine_ocupada ||
        quantidade_espera(sistema) > 0) {

        return 0;
    }

    sistema->estado = ENCERRADA;

    return 1;
}

// Exibe a apuracao completa
void exibir_resultados(
    const SistemaVotacao *sistema
) {
    if (sistema == NULL) {
        return;
    }

    int validos = total_votos(
        sistema->candidatos
    );

    printf("\n================================\n");
    printf("       RESULTADOS ELEITORAIS\n");
    printf("================================\n");

    exibir_ranking(sistema->candidatos);

    printf("\n--- RESUMO DA ELEICAO ---\n");

    printf("Eleitores cadastrados: %d\n",
           sistema->total_eleitores);

    printf("Eleitores que votaram: %d\n",
           sistema->total_votantes);

    printf("Eleitores aguardando: %d\n",
           quantidade_espera(sistema));

    printf("Votos validos: %d\n", validos);

    printf("Votos brancos: %d\n",
           sistema->votos_brancos);

    printf("Votos nulos: %d\n",
           sistema->votos_nulos);

    printf("Total de votos: %d\n",
           validos +
           sistema->votos_brancos +
           sistema->votos_nulos);

    if (sistema->estado == ENCERRADA) {

        printf("Status: Eleicao encerrada\n");

        if (validos == 0) {

            printf("Nenhum voto valido.\n");

        } else {

            NoCandidato *lider =
                sistema->candidatos->inicio;

            if (lider->proximo != NULL &&
                lider->candidato.votos ==
                lider->proximo->candidato.votos) {

                printf("Resultado: Empate na lideranca.\n");

            } else {

                printf("Vencedor: %s\n",
                       lider->candidato.nome);
            }
        }

    } else if (sistema->estado == EM_ANDAMENTO) {

        printf("Status: Eleicao em andamento\n");

    } else {

        printf("Status: Em preparacao\n");
    }
}

// Libera toda a memoria do sistema
void liberar_sistema(SistemaVotacao *sistema) {

    if (sistema == NULL) {
        return;
    }

    liberar_fila(sistema->fila_comum);

    liberar_fila_prioridade(
        sistema->fila_prioritaria
    );

    liberar_lista(sistema->candidatos);

    RegistroEleitor *atual = sistema->registros;

    while (atual != NULL) {

        RegistroEleitor *proximo =
            atual->proximo;

        free(atual);

        atual = proximo;
    }

    free(sistema);
}
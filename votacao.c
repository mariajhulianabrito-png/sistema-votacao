#include "votacao.h"

// ========================================
// LISTA.C
// ========================================
#include <stdio.h>
#include <stdlib.h>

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

// ========================================
// FILA.C
// ========================================
#include <stdio.h>
#include <stdlib.h>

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

// ========================================
// FILA_PRIORIDADE.C
// ========================================
#include <stdio.h>
#include <stdlib.h>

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

// ========================================
// VOTACAO.C
// ========================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// ========================================
// CONSULTAS.C
// ========================================
#include <stddef.h>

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


#ifndef VOTACAO_H
#define VOTACAO_H

// ========================================
// LISTA.H
// ========================================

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


// ========================================
// FILA.H
// ========================================

// Dados de cada eleitor
typedef struct {
    int id;
    char nome[100];
    int idade;
    int prioridade;
} Eleitor;

// No da fila encadeada
typedef struct NoFila {
    Eleitor eleitor;
    struct NoFila *proximo;
} NoFila;

// Estrutura de controle da fila
typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

// Prototipos das funcoes
Fila *criar_fila(void);

int fila_vazia(const Fila *fila);

int enfileirar(Fila *fila, Eleitor eleitor);

int desenfileirar(Fila *fila, Eleitor *eleitor);

int consultar_inicio(const Fila *fila, Eleitor *eleitor);

void exibir_fila(const Fila *fila);

void liberar_fila(Fila *fila);


// ========================================
// FILA_PRIORIDADE.H
// ========================================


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


// ========================================
// VOTACAO.H
// ========================================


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


// ========================================
// CONSULTAS.H
// ========================================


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

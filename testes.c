#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "votacao.h"

// Testa o funcionamento FIFO da fila comum
static void testar_fila_comum(void) {

    Fila *fila = criar_fila();

    assert(fila != NULL);
    assert(fila_vazia(fila));

    Eleitor a = {1, "Joao", 25, 0};
    Eleitor b = {2, "Carlos", 30, 0};
    Eleitor c = {3, "Ricardo", 45, 0};

    assert(enfileirar(fila, a));
    assert(enfileirar(fila, b));
    assert(enfileirar(fila, c));

    assert(fila->tamanho == 3);

    Eleitor resultado;

    assert(consultar_inicio(fila, &resultado));
    assert(resultado.id == 1);
    assert(fila->tamanho == 3);

    assert(desenfileirar(fila, &resultado));
    assert(resultado.id == 1);

    assert(desenfileirar(fila, &resultado));
    assert(resultado.id == 2);

    assert(desenfileirar(fila, &resultado));
    assert(resultado.id == 3);

    assert(fila_vazia(fila));
    assert(fila->tamanho == 0);
    assert(fila->fim == NULL);

    assert(!desenfileirar(fila, &resultado));

    liberar_fila(fila);

    printf("[OK] Fila comum: ordem FIFO correta.\n");
}

// Testa a ordem de atendimento preferencial
static void testar_fila_prioridade(void) {

    FilaPrioridade *fila = criar_fila_prioridade();

    assert(fila != NULL);
    assert(fila_prioridade_vazia(fila));

    Eleitor a = {1, "Helena", 65, 1};
    Eleitor b = {2, "Beatriz", 28, 1};
    Eleitor c = {3, "Maria", 85, 2};
    Eleitor d = {4, "Antonio", 82, 2};

    assert(inserir_prioridade(fila, a));
    assert(inserir_prioridade(fila, b));
    assert(inserir_prioridade(fila, c));
    assert(inserir_prioridade(fila, d));

    assert(fila->tamanho == 4);

    Eleitor resultado;

    assert(consultar_prioridade(fila, &resultado));
    assert(resultado.id == 3);
    assert(fila->tamanho == 4);

    assert(remover_prioridade(fila, &resultado));
    assert(resultado.id == 3);

    assert(remover_prioridade(fila, &resultado));
    assert(resultado.id == 4);

    assert(remover_prioridade(fila, &resultado));
    assert(resultado.id == 1);

    assert(remover_prioridade(fila, &resultado));
    assert(resultado.id == 2);

    assert(fila_prioridade_vazia(fila));
    assert(fila->tamanho == 0);

    assert(!remover_prioridade(fila, &resultado));

    liberar_fila_prioridade(fila);

    printf("[OK] Fila de prioridade: ordem correta.\n");
}

// Testa a lista encadeada e o ranking
static void testar_lista_candidatos(void) {

    ListaCandidatos *lista = criar_lista();

    assert(lista != NULL);
    assert(lista_vazia(lista));

    Candidato a = {10, "Ana", "Partido A", 0};
    Candidato b = {20, "Pedro", "Partido B", 0};
    Candidato c = {30, "Lucas", "Partido C", 0};

    assert(inserir_candidato(lista, a));
    assert(inserir_candidato(lista, b));
    assert(inserir_candidato(lista, c));

    assert(!inserir_candidato(lista, a));

    assert(lista->tamanho == 3);

    assert(registrar_voto(lista, 20));
    assert(registrar_voto(lista, 20));
    assert(registrar_voto(lista, 30));

    assert(lista->inicio->candidato.numero == 20);
    assert(lista->inicio->candidato.votos == 2);

    assert(registrar_voto(lista, 30));
    assert(registrar_voto(lista, 30));

    // Lucas ultrapassa Pedro no ranking
    assert(lista->inicio->candidato.numero == 30);

    assert(total_votos(lista) == 5);

    assert(!registrar_voto(lista, 99));

    // Nao permite remover candidato com votos
    assert(!remover_candidato(lista, 30));

    // Ana ainda nao recebeu votos
    assert(remover_candidato(lista, 10));
    assert(lista->tamanho == 2);

    liberar_lista(lista);

    printf("[OK] Lista encadeada: ranking atualizado.\n");
}

// Testa a classificacao dos eleitores
static void testar_classificacao(void) {

    assert(calcular_prioridade(25, 0) == 0);
    assert(calcular_prioridade(59, 0) == 0);
    assert(calcular_prioridade(60, 0) == 1);
    assert(calcular_prioridade(79, 0) == 1);
    assert(calcular_prioridade(80, 0) == 2);
    assert(calcular_prioridade(85, 0) == 2);
    assert(calcular_prioridade(25, 1) == 1);

    printf("[OK] Classificacao de prioridades.\n");
}

// Testa uma eleicao completa
static void testar_eleicao(void) {

    SistemaVotacao *sistema = criar_sistema();

    assert(sistema != NULL);
    assert(sistema->estado == PREPARACAO);

    // Nao inicia sem candidatos
    assert(!iniciar_eleicao(sistema));

    assert(cadastrar_candidato(
        sistema, 10, "Ana", "Partido A"
    ));

    assert(cadastrar_candidato(
        sistema, 20, "Pedro", "Partido B"
    ));

    assert(cadastrar_eleitor(
        sistema, 101, "Joao", 25, 0
    ));

    assert(cadastrar_eleitor(
        sistema, 102, "Helena", 65, 0
    ));

    assert(cadastrar_eleitor(
        sistema, 103, "Maria", 85, 0
    ));

    // Impede cadastro duplicado
    assert(!cadastrar_eleitor(
        sistema, 101, "Joao", 25, 0
    ));

    // Impede cadastro de menor de 16 anos
    assert(!cadastrar_eleitor(
        sistema, 104, "Menor", 15, 0
    ));

    assert(sistema->total_eleitores == 3);
    assert(quantidade_espera(sistema) == 3);

    // Nao permite votar antes do inicio
    assert(!computar_voto(sistema, 10));

    assert(iniciar_eleicao(sistema));

    // Nao permite cadastrar candidato apos inicio
    assert(!cadastrar_candidato(
        sistema, 30, "Lucas", "Partido C"
    ));

    // Maria deve ser atendida primeiro
    assert(chamar_proximo_eleitor(sistema));
    assert(sistema->eleitor_atual.id == 103);

    // Impede dois eleitores na cabine
    assert(!chamar_proximo_eleitor(sistema));

    // Impede encerramento com eleitores pendentes
    assert(!encerrar_eleicao(sistema));

    // Primeiro voto: valido
    assert(computar_voto(sistema, 20));

    // Impede novo voto sem outro eleitor
    assert(!computar_voto(sistema, 20));

    // Impede que eleitor que ja votou volte a fila
    assert(!cadastrar_eleitor(
        sistema, 103, "Maria", 85, 0
    ));

    // Helena: voto em branco
    assert(chamar_proximo_eleitor(sistema));
    assert(sistema->eleitor_atual.id == 102);
    assert(computar_voto(sistema, VOTO_BRANCO));

    // Joao: voto nulo
    assert(chamar_proximo_eleitor(sistema));
    assert(sistema->eleitor_atual.id == 101);
    assert(computar_voto(sistema, 99));

    // Confere os resultados
    assert(sistema->total_votantes == 3);
    assert(sistema->votos_brancos == 1);
    assert(sistema->votos_nulos == 1);
    assert(total_votos(sistema->candidatos) == 1);

    assert(quantidade_espera(sistema) == 0);
    assert(sistema->cabine_ocupada == 0);

    assert(encerrar_eleicao(sistema));
    assert(sistema->estado == ENCERRADA);

    // Bloqueia operacoes apos encerramento
    assert(!computar_voto(sistema, 10));
    assert(!chamar_proximo_eleitor(sistema));

    assert(!cadastrar_eleitor(
        sistema, 105, "Carlos", 30, 0
    ));

    liberar_sistema(sistema);

    printf("[OK] Eleicao completa e regras de votacao.\n");
}

// Executa todos os testes
int main(void) {

    printf("\n====================================\n");
    printf("     TESTES DO SISTEMA ELEITORAL\n");
    printf("====================================\n\n");

    testar_fila_comum();
    testar_fila_prioridade();
    testar_lista_candidatos();
    testar_classificacao();
    testar_eleicao();

    printf("\n====================================\n");
    printf(" TODOS OS TESTES FORAM APROVADOS!\n");
    printf("====================================\n");

    return EXIT_SUCCESS;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "votacao.h"

// Le um texto com seguranca
static void ler_texto(
    const char *mensagem,
    char *texto,
    int tamanho
) {
    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL) {
        texto[0] = '\0';
        return;
    }

    if (strchr(texto, '\n') != NULL) {
        texto[strcspn(texto, "\n")] = '\0';
    } else {
        int c;

        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

// Le e valida um numero inteiro
static int ler_inteiro(const char *mensagem) {
    char entrada[100];

    while (1) {
        ler_texto(mensagem, entrada, sizeof(entrada));

        if (feof(stdin)) {
            return INT_MIN;
        }

        char *fim;
        errno = 0;

        long valor = strtol(entrada, &fim, 10);

        if (fim != entrada &&
            *fim == '\0' &&
            errno == 0 &&
            valor > INT_MIN &&
            valor <= INT_MAX) {

            return (int) valor;
        }

        printf("Entrada invalida. Digite um numero.\n");
    }
}

// Exibe o menu principal
static void exibir_menu(void) {
    printf("\n====================================\n");
    printf("    SISTEMA DE VOTACAO ELEITORAL\n");
    printf("====================================\n");

    printf("1. Cadastrar candidato\n");
    printf("2. Cadastrar eleitor\n");
    printf("3. Iniciar eleicao\n");
    printf("4. Visualizar filas\n");
    printf("5. Chamar proximo eleitor\n");
    printf("6. Registrar voto\n");
    printf("7. Visualizar apuracao\n");
    printf("8. Encerrar eleicao\n");
    printf("9. Carregar dados de demonstracao\n");
    printf("0. Sair do sistema\n");

    printf("====================================\n");
}

// Interface de cadastro de candidatos
static void menu_cadastrar_candidato(
    SistemaVotacao *sistema
) {
    char nome[100];
    char partido[50];

    printf("\n--- CADASTRO DE CANDIDATO ---\n");

    int numero = ler_inteiro("Numero (10 a 99): ");

    ler_texto("Nome: ", nome, sizeof(nome));

    ler_texto("Partido ficticio: ",
              partido, sizeof(partido));

    if (cadastrar_candidato(
            sistema, numero, nome, partido)) {

        printf("Candidato cadastrado com sucesso!\n");

    } else {

        printf("Nao foi possivel cadastrar.\n");
        printf("Verifique os dados e o estado da eleicao.\n");
    }
}

// Interface de cadastro de eleitores
static void menu_cadastrar_eleitor(
    SistemaVotacao *sistema
) {
    char nome[100];

    printf("\n--- CADASTRO DE ELEITOR ---\n");

    int id = ler_inteiro("Identificacao: ");

    ler_texto("Nome: ", nome, sizeof(nome));

    int idade = ler_inteiro("Idade: ");

    int preferencial;

    do {
        preferencial = ler_inteiro(
            "Possui atendimento preferencial? (1-Sim / 0-Nao): "
        );

        if (preferencial == INT_MIN) {
            return;
        }

    } while (preferencial != 0 && preferencial != 1);

    if (cadastrar_eleitor(
            sistema, id, nome, idade, preferencial)) {

        printf("Eleitor cadastrado com sucesso!\n");

        int prioridade = calcular_prioridade(
            idade, preferencial
        );

        if (prioridade == PRIORIDADE_ESPECIAL) {

            printf("Destino: Prioridade especial.\n");

        } else if (
            prioridade == PRIORIDADE_PREFERENCIAL
        ) {

            printf("Destino: Fila preferencial.\n");

        } else {

            printf("Destino: Fila comum.\n");
        }

    } else {

        printf("Falha no cadastro do eleitor.\n");
        printf("Verifique os dados ou cadastro duplicado.\n");
    }
}

// Exibe as duas filas
static void menu_visualizar_filas(
    const SistemaVotacao *sistema
) {
    printf("\n===== FILAS DE ATENDIMENTO =====\n");

    exibir_fila_prioridade(
        sistema->fila_prioritaria
    );

    exibir_fila(sistema->fila_comum);

    printf("\nTotal aguardando: %d\n",
           quantidade_espera(sistema));

    if (sistema->cabine_ocupada) {

        printf("Cabine: OCUPADA\n");

        printf("Eleitor atual: %s\n",
               sistema->eleitor_atual.nome);

    } else {

        printf("Cabine: LIVRE\n");
    }
}

// Chama o proximo eleitor
static void menu_chamar_eleitor(
    SistemaVotacao *sistema
) {
    if (chamar_proximo_eleitor(sistema)) {

        printf("\n--- ELEITOR CONVOCADO ---\n");

        printf("Nome: %s\n",
               sistema->eleitor_atual.nome);

        printf("ID: %d\n",
               sistema->eleitor_atual.id);

        printf("Prioridade: %d\n",
               sistema->eleitor_atual.prioridade);

        printf("Eleitor autorizado a votar.\n");

    } else {

        printf("Nao foi possivel chamar um eleitor.\n");
        printf("Verifique a fila, a cabine e a eleicao.\n");
    }
}

// Exibe os candidatos sem mostrar os votos
static void exibir_candidatos(
    const ListaCandidatos *lista
) {
    printf("\n--- CANDIDATOS ---\n");

    // Exibe por numero, sem revelar o ranking
    for (int numero = 10; numero <= 99; numero++) {

        const NoCandidato *atual =
            buscar_candidato(lista, numero);

        if (atual != NULL) {

            printf("%d - %s (%s)\n",
                   atual->candidato.numero,
                   atual->candidato.nome,
                   atual->candidato.partido);
        }
    }
}

// Interface da urna eleitoral
static void menu_registrar_voto(
    SistemaVotacao *sistema
) {
    if (!sistema->cabine_ocupada ||
        sistema->estado != EM_ANDAMENTO) {

        printf("Nenhum eleitor autorizado a votar.\n");

        return;
    }

    printf("\n====================================\n");
    printf("           URNA ELETRONICA\n");
    printf("====================================\n");

    exibir_candidatos(sistema->candidatos);

    printf("\n0 - Voto em branco\n");
    printf("-1 - Voto nulo\n");

    int numero = ler_inteiro(
        "\nDigite o numero do candidato: "
    );

    if (numero == INT_MIN) {
        return;
    }

    if (numero == VOTO_BRANCO) {

        printf("VOTO EM BRANCO\n");

    } else if (numero == VOTO_NULO) {

        printf("VOTO NULO\n");

    } else if (numero >= 10 && numero <= 99) {

        NoCandidato *candidato = buscar_candidato(
            sistema->candidatos, numero
        );

        if (candidato != NULL) {

            printf("Candidato: %s\n",
                   candidato->candidato.nome);

            printf("Partido: %s\n",
                   candidato->candidato.partido);

        } else {

            printf("Numero inexistente. VOTO NULO.\n");
        }

    } else {

        printf("Numero invalido.\n");
        return;
    }

    int confirmar = ler_inteiro(
        "Confirmar voto? (1-Sim / 0-Corrigir): "
    );

    if (confirmar == 0) {

        printf("Voto nao registrado. Digite novamente.\n");

        return;
    }

    if (confirmar != 1) {

        printf("Confirmacao invalida.\n");

        return;
    }

    if (computar_voto(sistema, numero)) {

        printf("\n============================\n");
        printf("            FIM\n");
        printf("    VOTO REGISTRADO COM SUCESSO\n");
        printf("============================\n");

    } else {

        printf("Erro ao registrar voto.\n");
    }
}

// Carrega dados ficticios para apresentacao
static void carregar_demonstracao(
    SistemaVotacao *sistema
) {
    if (sistema->estado != PREPARACAO ||
        sistema->total_eleitores > 0 ||
        !lista_vazia(sistema->candidatos)) {

        printf("A demonstracao exige um sistema vazio.\n");

        return;
    }

    int sucesso = 1;

    sucesso &= cadastrar_candidato(
        sistema, 10, "Ana Silva", "Partido A"
    );

    sucesso &= cadastrar_candidato(
        sistema, 20, "Pedro Santos", "Partido B"
    );

    sucesso &= cadastrar_candidato(
        sistema, 30, "Lucas Costa", "Partido C"
    );

    sucesso &= cadastrar_eleitor(
        sistema, 101, "Joao", 25, 0
    );

    sucesso &= cadastrar_eleitor(
        sistema, 102, "Helena", 65, 0
    );

    sucesso &= cadastrar_eleitor(
        sistema, 103, "Carlos", 30, 0
    );

    sucesso &= cadastrar_eleitor(
        sistema, 104, "Maria", 85, 0
    );

    sucesso &= cadastrar_eleitor(
        sistema, 105, "Beatriz", 28, 1
    );

    sucesso &= cadastrar_eleitor(
        sistema, 106, "Ricardo", 45, 0
    );

    sucesso &= cadastrar_eleitor(
        sistema, 107, "Antonio", 82, 0
    );

    if (sucesso) {

        printf("\nDados carregados com sucesso!\n");
        printf("3 candidatos cadastrados.\n");
        printf("7 eleitores cadastrados.\n");

    } else {

        printf("Falha parcial ao carregar demonstracao.\n");
        printf("Reinicie o sistema e tente novamente.\n");
    }
}

// Funcao principal
int main(void) {

    SistemaVotacao *sistema = criar_sistema();

    if (sistema == NULL) {

        printf("Erro ao inicializar o sistema.\n");

        return EXIT_FAILURE;
    }

    int opcao;

    do {

        exibir_menu();

        opcao = ler_inteiro("Escolha uma opcao: ");

        switch (opcao) {

            case 1:
                menu_cadastrar_candidato(sistema);
                break;

            case 2:
                menu_cadastrar_eleitor(sistema);
                break;

            case 3:

                if (iniciar_eleicao(sistema)) {

                    printf("Eleicao iniciada!\n");

                } else {

                    printf("Nao foi possivel iniciar.\n");
                }

                break;

            case 4:
                menu_visualizar_filas(sistema);
                break;

            case 5:
                menu_chamar_eleitor(sistema);
                break;

            case 6:
                menu_registrar_voto(sistema);
                break;

            case 7:
                exibir_resultados(sistema);
                break;

            case 8:

                if (encerrar_eleicao(sistema)) {

                    printf("Eleicao encerrada!\n");

                    exibir_resultados(sistema);

                } else {

                    printf("Nao foi possivel encerrar.\n");
                    printf("Verifique os eleitores pendentes.\n");
                }

                break;

            case 9:
                carregar_demonstracao(sistema);
                break;

            case INT_MIN:
            case 0:
                printf("\nEncerrando o sistema...\n");
                opcao = 0;
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    // Libera todas as estruturas dinamicas
    liberar_sistema(sistema);

    printf("Memoria liberada. Ate logo!\n");

    return EXIT_SUCCESS;
}
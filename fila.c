#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tipos de consulta
typedef enum {
    RETORNO = 1,
    PRIMEIRA,
    EMERGENCIA
} TipoConsulta;

//  paciente
typedef struct Paciente {
    char nome[50];
    int idade;
    TipoConsulta tipoConsulta;
    struct Paciente* proximo;
} Paciente;

// Fila do consultório
typedef struct {
    Paciente* inicio;
    Paciente* fim;
} Fila;

// Protótipos das funções
void inicializarFila(Fila* fila);
int filaVazia(Fila* fila);
Paciente* criarPaciente(const char* nome, int idade, TipoConsulta tipo);
void enfileirar(Fila* fila, const char* nome, int idade, TipoConsulta tipo);
void desenfileirar(Fila* fila);
void mostrarFila(Fila* fila);

// Inicializa fila
void inicializarFila(Fila* fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

// Verifica se fila está vazia
int filaVazia(Fila* fila) {
    return fila->inicio == NULL;
}

// Cria e preenche novo paciente
Paciente* criarPaciente(const char* nome, int idade, TipoConsulta tipo) {
    Paciente* novo = (Paciente*) malloc(sizeof(Paciente));
    if (!novo) {
        printf("Erro de memória.\n");
        return NULL;
    }
    strcpy(novo->nome, nome);
    novo->idade = idade;
    novo->tipoConsulta = tipo;
    novo->proximo = NULL;
    return novo;
}

// Enfileira paciente com prioridade para emergência
void enfileirar(Fila* fila, const char* nome, int idade, TipoConsulta tipo) {
    Paciente* novo = criarPaciente(nome, idade, tipo);
    if (!novo) return;

    if (tipo == EMERGENCIA) {
        // Inserir no início (prioridade)
        novo->proximo = fila->inicio;
        fila->inicio = novo;
        if (fila->fim == NULL)
            fila->fim = novo;
        printf("Paciente \"%s\" (EMERGÊNCIA) adicionado com prioridade.\n", nome);
    } else {
        // Inserir no final
        if (filaVazia(fila)) {
            fila->inicio = novo;
        } else {
            fila->fim->proximo = novo;
        }
        fila->fim = novo;
        printf("Paciente \"%s\" adicionado à fila.\n", nome);
    }
}

// Remove paciente (atendimento)
void desenfileirar(Fila* fila) {
    if (filaVazia(fila)) {
        printf("Fila vazia.\n");
        return;
    }

    Paciente* atendido = fila->inicio;
    printf("\nAtendendo paciente:\n");
    printf("Nome: %s\n", atendido->nome);
    printf("Idade: %d\n", atendido->idade);
    printf("Tipo de consulta: ");
    switch (atendido->tipoConsulta) {
        case RETORNO: printf("Consulta de Retorno\n"); break;
        case PRIMEIRA: printf("Primeira Consulta\n"); break;
        case EMERGENCIA: printf("Emergência\n"); break;
    }

    fila->inicio = atendido->proximo;
    free(atendido);

    if (fila->inicio == NULL)
        fila->fim = NULL;
}

// Exibe a fila atual
void mostrarFila(Fila* fila) {
    if (filaVazia(fila)) {
        printf("Fila está vazia.\n");
        return;
    }

    Paciente* atual = fila->inicio;
    int pos = 1;
    printf("\nPacientes na fila:\n");
    while (atual != NULL) {
        printf("\nPaciente %d:\n", pos++);
        printf("Nome: %s\n", atual->nome);
        printf("Idade: %d\n", atual->idade);
        printf("Tipo de consulta: ");
        switch (atual->tipoConsulta) {
            case RETORNO: printf("Consulta de Retorno\n"); break;
            case PRIMEIRA: printf("Primeira Consulta\n"); break;
            case EMERGENCIA: printf("Emergência\n"); break;
        }
        atual = atual->proximo;
    }
}

// Menu principal
int main(void) {
    Fila fila;
    inicializarFila(&fila);

    int opcao;
    char nome[50];
    int idade;
    int tipo;
    char input[10];

    do {
        printf("\n=== CONSULTÓRIO MÉDICO ===\n");
        printf("1. Adicionar paciente à fila\n");
        printf("2. Atender próximo paciente\n");
        printf("3. Mostrar fila de pacientes\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Erro ao ler entrada.\n");
            continue;
        }
        
        if (sscanf(input, "%d", &opcao) != 1) {
            printf("Opção inválida.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                printf("Nome do paciente: ");
                if (fgets(nome, sizeof(nome), stdin) == NULL) {
                    printf("Erro ao ler nome.\n");
                    break;
                }
                nome[strcspn(nome, "\n")] = '\0';

                printf("Idade: ");
                if (fgets(input, sizeof(input), stdin) == NULL || 
                    sscanf(input, "%d", &idade) != 1 || 
                    idade < 0 || idade > 120) {
                    printf("Idade inválida!\n");
                    break;
                }

                printf("Tipo de consulta:\n");
                printf("1. Consulta de Retorno\n");
                printf("2. Primeira Consulta\n");
                printf("3. Emergência\n");
                printf("Escolha: ");
                
                if (fgets(input, sizeof(input), stdin) == NULL || 
                    sscanf(input, "%d", &tipo) != 1) {
                    printf("Tipo inválido!\n");
                    break;
                }

                if (tipo < 1 || tipo > 3) {
                    printf("Tipo inválido!\n");
                    break;
                }

                enfileirar(&fila, nome, idade, (TipoConsulta) tipo);
                break;

            case 2:
                desenfileirar(&fila);
                break;

            case 3:
                mostrarFila(&fila);
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opção inválida.\n");
        }

    } while (opcao != 0);

    // Limpar a fila antes de encerrar
    while (!filaVazia(&fila)) {
        desenfileirar(&fila);
    }

    return 0;
}


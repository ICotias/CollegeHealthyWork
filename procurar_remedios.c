#include <stdio.h>
#include <string.h>

#define MAX_MEDICAMENTOS 100

typedef struct {
    char sku[20];
    char nome[50];
    int quantidade;
} Medicamento;

Medicamento estoque[MAX_MEDICAMENTOS];
int total_medicamentos = 0;

// Função para encontrar o índice do medicamento pelo código SKU
int encontrarMedicamento(char sku[]) {
    for (int i = 0; i < total_medicamentos; i++) {
        if (strcmp(estoque[i].sku, sku) == 0) {
            return i;
        }
    }
    return -1;
}

// Função para encontrar o índice do medicamento pelo nome
int encontrarMedicamentoPorNome(char nome[]) {
    for (int i = 0; i < total_medicamentos; i++) {
        if (strcmp(estoque[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

// Cadastrar novo medicamento
void cadastrarMedicamento(void) {
    if (total_medicamentos >= MAX_MEDICAMENTOS) {
        printf("Limite de medicamentos atingido!\n");
        return;
    }

    Medicamento m;
    printf("Código SKU do medicamento: ");
    scanf(" %19s", m.sku);  

    if (encontrarMedicamento(m.sku) != -1) {
        printf("SKU já cadastrado!\n");
        return;
    }

    printf("Nome do medicamento: ");
    scanf(" %[^\n]", m.nome);

    // Verifica se já existe um medicamento com o mesmo nome
    if (encontrarMedicamentoPorNome(m.nome) != -1) {
        printf("Nome de medicamento já cadastrado!\n");
        return;
    }

    m.quantidade = 0;  // Inicia com zero no estoque

    estoque[total_medicamentos++] = m;
    printf("Medicamento cadastrado com sucesso!\n");
}

// Entrada de estoque
void entradaEstoque(void) {
    char sku[20];
    int qtd;
    printf("Código SKU do medicamento: ");
    scanf(" %19s", sku);

    int idx = encontrarMedicamento(sku);
    if (idx == -1) {
        printf("Medicamento não encontrado!\n");
        return;
    }

    printf("Quantidade de entrada: ");
    scanf("%d", &qtd);
    estoque[idx].quantidade += qtd;

    printf("Entrada registrada. Novo saldo: %d\n", estoque[idx].quantidade);
}

// Saída de estoque
void saidaEstoque(void) {
    char sku[20];
    int qtd;
    printf("Código SKU do medicamento: ");
    scanf(" %19s", sku);

    int idx = encontrarMedicamento(sku);
    if (idx == -1) {
        printf("Medicamento não encontrado!\n");
        return;
    }

    printf("Quantidade de saída: ");
    scanf("%d", &qtd);

    if (qtd > estoque[idx].quantidade) {
        printf("Estoque insuficiente! Saldo atual: %d\n", estoque[idx].quantidade);
        return;
    }

    estoque[idx].quantidade -= qtd;
    printf("Saída registrada. Novo saldo: %d\n", estoque[idx].quantidade);
}

// Verificar saldo de um medicamento
void verificarSaldo(void) {
    char sku[20];
    printf("Código SKU do medicamento: ");
    scanf(" %19s", sku);

    int idx = encontrarMedicamento(sku);
    if (idx == -1) {
        printf("Medicamento não encontrado!\n");
    } else {
        printf("Nome: %s | Saldo: %d\n", estoque[idx].nome, estoque[idx].quantidade);
    }
}

// Listar todos os medicamentos
void listarMedicamentos(void) {
    if (total_medicamentos == 0) {
        printf("Nenhum medicamento cadastrado.\n");
        return;
    }

    printf("\n--- Lista de Medicamentos ---\n");
    for (int i = 0; i < total_medicamentos; i++) {
        printf("SKU: %s | Nome: %s | Quantidade: %d\n",
               estoque[i].sku, estoque[i].nome, estoque[i].quantidade);
    }
    printf("------------------------------\n");
}

int main(void) {
    int opcao;

    do {
        printf("\n=== Controle de Estoque de Medicamentos ===\n");
        printf("1. Cadastrar medicamento\n");
        printf("2. Entrada de estoque\n");
        printf("3. Saída de estoque\n");
        printf("4. Verificar saldo\n");
        printf("5. Listar medicamentos\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrarMedicamento(); break;
            case 2: entradaEstoque(); break;
            case 3: saidaEstoque(); break;
            case 4: verificarSaldo(); break;
            case 5: listarMedicamentos(); break;
            case 0: printf("Encerrando o programa...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}

#include <stdio.h> 
#include <string.h>

#define MAX 100

typedef struct {
    char nome[100];
    int idade;
    char telefone[20];
    char numero_carteirinha[20];
} Paciente;

typedef struct {
    char nome[100];
    char especialidade[50];
} Profissional;

typedef struct {
    char profissional_nome[100];
    char data[11];
    char hora[6];
    int disponivel;
} Horario;

typedef struct {
    char paciente_nome[100];
    char numero_carteirinha[20];
    char horario_hora[6];
    char data[11];
    char profissional_nome[100];
} Consulta;

Paciente pacientes[MAX];
int total_pacientes = 0;

Horario horarios[MAX];
int total_horarios = 0;

Consulta consultas[MAX];
int total_consultas = 0;

Profissional profissionais[] = {
    {"Dra Fernanda Barros", "Clinico Geral"},
    {"Dr. Thiago Lima", "Geriatra"},
    {"Dra. Nelida Fernandes", "Pediatra"}
};

int total_profissionais = 3;

int carteirinhaExiste(const char* numero) {
    for (int i = 0; i < total_pacientes; i++) {
        if (strcmp(pacientes[i].numero_carteirinha, numero) == 0) {
            return 1;
        }
    }
    return 0;
}

void cadastrarPaciente(void) {
    if (total_pacientes >= MAX) {
        printf("Limite de pacientes atingido.\n");
        return;
    }

    char numero[20];
    printf("\nCadastro de Paciente:\n");
    printf("Número da carteirinha: ");
    scanf(" %[^\n]", numero);

    if (carteirinhaExiste(numero)) {
        printf("Paciente com essa carteirinha já está cadastrado e pode já ter uma consulta agendada.\n");
        return;
    }

    strcpy(pacientes[total_pacientes].numero_carteirinha, numero);
    printf("Nome: ");
    scanf(" %[^\n]", pacientes[total_pacientes].nome);
    printf("Idade: ");
    scanf("%d", &pacientes[total_pacientes].idade);
    printf("Telefone: ");
    scanf(" %[^\n]", pacientes[total_pacientes].telefone);

    total_pacientes++;
    printf("Paciente cadastrado com sucesso!\n");
}

void exibirProfissionais(void) {
    printf("\nProfissionais disponíveis:\n");
    for (int i = 0; i < total_profissionais; i++) {
        printf("- %s (%s)\n", profissionais[i].nome, profissionais[i].especialidade);
    }
}

void gerarHorarios(void) {
    const char* horas[] = {"08:00", "08:30", "09:00", "09:30", "10:00", "10:30", "11:00", "11:30"};
    const char* data = "30/05/2025";

    for (int i = 0; i < total_profissionais; i++) {
        for (int j = 0; j < 8; j++) {
            strcpy(horarios[total_horarios].profissional_nome, profissionais[i].nome);
            strcpy(horarios[total_horarios].data, data);
            strcpy(horarios[total_horarios].hora, horas[j]);
            horarios[total_horarios].disponivel = 1;
            total_horarios++;
        }
    }
}

void exibirHorariosDisponiveis(void) {
    printf("\nHorários disponíveis:\n");
    for (int i = 0; i < total_horarios; i++) {
        if (horarios[i].disponivel) {
            printf("%d. %s - %s (%s)\n", i, horarios[i].data, horarios[i].hora, horarios[i].profissional_nome);
        }
    }
}

int pacienteJaAgendado(const char* carteirinha, const char* data, const char* hora) {
    for (int i = 0; i < total_consultas; i++) {
        if (
            strcmp(consultas[i].numero_carteirinha, carteirinha) == 0 &&
            strcmp(consultas[i].data, data) == 0 &&
            strcmp(consultas[i].horario_hora, hora) == 0
        ) {
            return 1;
        }
    }
    return 0;
}

void agendarConsulta(void) {
    if (total_pacientes == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }

    char carteirinha[20];
    printf("Digite o número da carteirinha do paciente: ");
    scanf(" %[^\n]", carteirinha);

    int encontrado = 0;
    int pos_paciente = -1;
    for (int i = 0; i < total_pacientes; i++) {
        if (strcmp(carteirinha, pacientes[i].numero_carteirinha) == 0) {
            encontrado = 1;
            pos_paciente = i;
            break;
        }
    }

    if (!encontrado) {
        printf("Paciente não encontrado. Cadastre-o primeiro.\n");
        return;
    }

    int jaTemConsulta = 0;
    for (int i = 0; i < total_consultas; i++) {
        if (strcmp(consultas[i].numero_carteirinha, carteirinha) == 0) {
            jaTemConsulta = 1;
            printf("\nATENÇÃO: Este paciente já tem uma consulta agendada:\n");
            printf("- %s às %s com %s\n",
                   consultas[i].data,
                   consultas[i].horario_hora,
                   consultas[i].profissional_nome);
            break;
        }
    }
    if (jaTemConsulta) {
        return;
    }

    exibirHorariosDisponiveis();

    int escolha;
    printf("Escolha o número do horário desejado: ");
    scanf("%d", &escolha);

    if (escolha < 0 || escolha >= total_horarios) {
        printf("Horário inválido.\n");
        return;
    }

    else if (pacienteJaAgendado(carteirinha, horarios[escolha].data, horarios[escolha].hora)) {
        printf("Paciente já possui uma consulta agendada nesse mesmo horário.\n");
        return;
    }

    strcpy(consultas[total_consultas].paciente_nome, pacientes[pos_paciente].nome);
    strcpy(consultas[total_consultas].numero_carteirinha, carteirinha);
    strcpy(consultas[total_consultas].horario_hora, horarios[escolha].hora);
    strcpy(consultas[total_consultas].data, horarios[escolha].data);
    strcpy(consultas[total_consultas].profissional_nome, horarios[escolha].profissional_nome);
    total_consultas++;

    horarios[escolha].disponivel = 0;

    printf("Consulta agendada com sucesso!\n");
}

void listarConsultas(void) {
    printf("\nConsultas agendadas:\n");
    for (int i = 0; i < total_consultas; i++) {
        printf("%s (%s) - %s às %s com %s\n",
               consultas[i].paciente_nome,
               consultas[i].numero_carteirinha,
               consultas[i].data,
               consultas[i].horario_hora,
               consultas[i].profissional_nome);
    }
}

int main(void) {
    gerarHorarios();

    int opcao;

    do {
        printf("\n--- Menu ---\n");
        printf("1. Cadastrar paciente\n");
        printf("2. Exibir profissionais\n");
        printf("3. Agendar consulta\n");
        printf("4. Listar consultas\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarPaciente();
                break;
            case 2:
                exibirProfissionais();
                break;
            case 3:
                agendarConsulta();
                break;
            case 4:
                listarConsultas();
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Protótipos das funções
int valid_name(const char *name);
int valid_age(const char *input);

int valid_name(const char *name)
{
    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z') ||
              name[i] == ' '))
        {
            return 0;
        }
    }
    return 1;
}

int valid_age(const char *input)
{
    char *endptr;
    long idade = strtol(input, &endptr, 10);
    if (*endptr != '\0' || input[0] == '\0')
    {
        printf("Erro: Idade deve ser um número inteiro.\n");
        return 0;
    }
    if (idade < 0 || idade > 120)
    {
        printf("Erro: Idade fora do intervalo permitido (0-120).\n");
        return 0;
    }
    return 1;
}

int main(void)
{
    char name[50], gender[25], input[50];
    int age, heartRate, option, bodyParts[14] = {0}, comorbidity[11] = {0};
    float temperature;
    char cor[300];
    int isPregnant = 0;

    const char *nomes_dores[] = {
        "Cabeça", "Perna esquerda", "Perna direita", "Braço esquerdo",
        "Braço direito", "Tórax", "Abdômen", "Pé esquerdo",
        "Pé direito", "Mão esquerda", "Mão direita", "Lombar",
        "Cervical", "Genital"};

    const char *nomes_comorbidades[] = {
        "Respiratório", "Cardiovascular", "Diabetes", "Hipertensão",
        "Renal", "Hepática", "Neurológicas", "Imunossupressão",
        "Obesidade", "Transplantados", "Portador de Trissomia"};

    printf("============ Triagem de Pacientes ============\n");

    while (1)
    {
        printf("Digite o nome do paciente: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) == 0 || !valid_name(name))
        {
            printf("Nome inválido. Por favor, digite apenas letras e espaços.\n");
        }
        else
        {
            break;
        }
    }

    while (1)
    {
        printf("Digite a idade do paciente: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (valid_age(input))
        {
            age = atoi(input);
            break;
        }
        else
        {
            printf("Idade inválida. Por favor, digite uma idade entre 0 e 120.\n");
        }
    }

    printf("Selecione o gênero do paciente: \n");
    while (1)
    {
        printf("1. Masculino\n");
        printf("2. Feminino\n");
        printf("3. Prefiro não informar\n");
        printf("Opção escolhida foi: ");
        scanf("%d", &option);
        getchar();

        if (option == 1)
        {
            strcpy(gender, "Masculino");
        }
        else if (option == 2)
        {
            strcpy(gender, "Feminino");
        }
        else if (option == 3)
        {
            strcpy(gender, "Prefiro não informar");
        }
        else
        {
            printf("Opção inválida\n");
            continue;
        }
        break;
    }

    if (strcmp(gender, "Feminino") == 0)
    {
        char resposta[8];
        printf("A paciente está grávida? (s/n): ");
        fgets(resposta, sizeof(resposta), stdin);
        resposta[strcspn(resposta, "\n")] = '\0';
        if (resposta[0] == 's' || resposta[0] == 'S')
        {
            isPregnant = 1;
        }
    }

    while (1)
    {
        printf("Digite a temperatura do paciente: ");
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Erro ao ler entrada.\n");
            continue;
        }
        if (sscanf(input, "%f", &temperature) == 1)
        {
            if (temperature >= 35.0 && temperature <= 42.0)
            {
                break;
            }
            printf("Temperatura fora do intervalo válido (35.0-42.0°C)!\n");
        }
        else
        {
            printf("Temperatura inválida! Digite um valor numérico.\n");
        }
    }

    while (1)
    {
        printf("Digite a frequência cardíaca do paciente: ");
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Erro ao ler entrada.\n");
            continue;
        }
        if (sscanf(input, "%d", &heartRate) == 1)
        {
            if (heartRate >= 40 && heartRate <= 200)
            {
                break;
            }
            printf("Frequência cardíaca fora do intervalo válido (40-200 bpm)!\n");
        }
        else
        {
            printf("Valor inválido! Digite um número inteiro.\n");
        }
    }

    printf("\n==== Indique em qual parte do corpo está a dor ====\n");
    for (int i = 0; i < 14; i++)
    {
        printf("%d. %s\n", i + 1, nomes_dores[i]);
    }

    int opcao_dor;
    do
    {
        printf("Pressione 0 caso não sinta dor alguma ou caso já tenha escolhido todas as partes: ");
        scanf("%d", &opcao_dor);
        getchar();

        if (opcao_dor >= 1 && opcao_dor <= 14)
        {
            bodyParts[opcao_dor - 1] = 1;
            printf("%s selecionado(a)\n", nomes_dores[opcao_dor - 1]);
        }
        else if (opcao_dor != 0)
        {
            printf("Opção inválida! Digite um número entre 1 e 14 ou 0 para terminar.\n");
        }
    } while (opcao_dor != 0);

    printf("\n==== Indique se o paciente possui alguma comorbidade ====\n");
    for (int i = 0; i < 11; i++)
    {
        printf("%d. %s\n", i + 1, nomes_comorbidades[i]);
    }
    printf("0. Nenhuma\n");

    int opcao_comorbidade;
    do
    {
        printf("Pressione 0 caso não tenha comorbidade alguma ou caso já tenha escolhido todas as comorbidades: ");
        scanf("%d", &opcao_comorbidade);
        getchar();

        if (opcao_comorbidade >= 1 && opcao_comorbidade <= 11)
        {
            comorbidity[opcao_comorbidade - 1] = 1;
            printf("%s selecionado(a)\n", nomes_comorbidades[opcao_comorbidade - 1]);
        }
        else if (opcao_comorbidade != 0)
        {
            printf("Opção inválida! Digite um número entre 1 e 11 ou 0 para terminar.\n");
        }
    } while (opcao_comorbidade != 0);

    int isElderly = (age >= 60);
    int hasCardiovascular = comorbidity[1]; // Índice 1 = Cardiovascular
    int hasDiabetes = comorbidity[2];       // Índice 2 = Diabetes
    int chestPain = bodyParts[5];           // Índice 5 = Tórax
    int abdominalPain = bodyParts[6];       // Índice 6 = Abdômen

    int isEmergency = 0;
    int isHighRisk = 0;
    int isMediumRisk = 0;
    int isLowRisk = 0;

    if (

        heartRate < 50 || heartRate > 140 || // FC extrema
        temperature >= 41 ||                 // Hipertermia grave

        (isPregnant && temperature >= 39.5) || // Febre em gestante
        (chestPain && hasCardiovascular) ||    // Dor torácica + histórico cardíaco

        (bodyParts[0] && temperature >= 39) || // Dor de cabeça + febre alta

        (abdominalPain && (hasDiabetes || isPregnant)) || // Dor abdominal em grupo de risco

        (isElderly && (temperature >= 40 ||           // Hipertermia em idoso
                       heartRate > 130 ||             // Taquicardia muito alta em idoso
                       (chestPain && heartRate > 120) // Dor torácica + taquicardia em idoso
                       )))
    {
        strcpy(cor, "Vermelho: Emergência (Atendimento imediato)");
        isEmergency = 1;
    }

    if (!isEmergency && ((temperature >= 39 && temperature < 41) || // Febre alta
                         (heartRate >= 120 && heartRate <= 140) ||  // Taquicardia significativa
                         (chestPain && !hasCardiovascular) ||       // Dor torácica sem histórico
                         (abdominalPain && age > 65) ||             // Dor abdominal em idoso
                         (isPregnant && temperature >= 38.5) ||     // Febre em gestante
                         (hasDiabetes && temperature >= 38) ||      // Febre em diabético

                         (isElderly && ((temperature >= 38.5 && temperature < 40) || // Febre alta em idoso
                                        (heartRate >= 110 && heartRate < 130) ||     // Taquicardia moderada em idoso
                                        (abdominalPain)                              // Dor abdominal em idoso
                                        ))))
    {
        strcpy(cor, "Laranja: Muito Urgente (Até 10 minutos)");
        isHighRisk = 1;
    }

    if (!isEmergency && !isHighRisk && ((temperature >= 37.8 && temperature < 39) || // Febre moderada
                                        (heartRate >= 100 && heartRate < 120) ||     // Taquicardia leve
                                        (chestPain && age < 12) ||                   // Dor torácica em criança
                                        (hasCardiovascular && heartRate > 90) ||     // Paciente cardíaco sintomático
                                        (isPregnant && heartRate >= 100) ||          // Gestante com taquicardia
                                        (bodyParts[5] && age > 60) ||                // Dor torácica em idoso

                                        (isElderly && ((temperature >= 37.5 && temperature < 38.5) || // Febre leve em idoso
                                                       (heartRate >= 95 && heartRate < 110)           // FC levemente elevada em idoso
                                                       ))))
    {
        strcpy(cor, "Amarelo: Urgente (Até 60 minutos)");
        isMediumRisk = 1;
    }

    if (!isEmergency && !isHighRisk && !isMediumRisk && ((temperature >= 37.3 && temperature < 37.8) || // Febre baixa
                                                         (heartRate >= 90 && heartRate < 100) ||        // FC elevada normal
                                                         (bodyParts[3] || bodyParts[4]) ||              // Dor em membros
                                                         (hasDiabetes && heartRate > 85) ||             // Diabético estável

                                                         (isElderly && ((temperature >= 37.0 && temperature < 37.5) || // Temperatura levemente elevada em idoso
                                                                        (heartRate >= 85 && heartRate < 95)            // FC levemente elevada em idoso
                                                                        ))))
    {
        strcpy(cor, "Verde: Pouco Urgente (Até 120 minutos)");
        isLowRisk = 1;
    }

    if (!isEmergency && !isHighRisk && !isMediumRisk && !isLowRisk)
    {
        strcpy(cor, "Azul: Não Urgente (Até 240 minutos)");
    }

    printf("\n============ Formulário da Triagem do Paciente: %s ============\n", name);
    printf("Idade: %d anos\n", age);
    printf("Gênero: %s\n", gender);

    if (strcmp(gender, "Feminino") == 0)
    {
        printf("Gestante: %s\n", isPregnant ? "Sim" : "Não");
    }

    printf("Temperatura: %.1f°C\n", temperature);
    printf("Frequência cardíaca: %d bpm\n", heartRate);

    printf("\nDores reportadas:\n");
    int tem_dor = 0;
    for (int i = 0; i < 14; i++)
    {
        if (bodyParts[i])
        {
            printf("- %s\n", nomes_dores[i]);
            tem_dor = 1;
        }
    }
    if (!tem_dor)
        printf("- Nenhuma dor específica reportada\n");

    printf("\nComorbidades:\n");
    int tem_comorbidade = 0;
    for (int i = 0; i < 11; i++)
    {
        if (comorbidity[i])
        {
            printf("- %s\n", nomes_comorbidades[i]);
            tem_comorbidade = 1;
        }
    }
    if (!tem_comorbidade)
        printf("- Nenhuma comorbidade reportada\n");

    printf("\nClassificação de risco: %s\n", cor);
    printf("====================================================\n");

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

float converter_altura(const char *input) {
    float valor;
    char unidade[10] = "";
    char *trimmed = strdup(input);
    char *end = trimmed + strlen(trimmed) - 1;
    while(end > trimmed && isspace(*end)) end--;
    *(end + 1) = '\0';
    if (sscanf(trimmed, "%f %s", &valor, unidade) == 2) {
        if (strcmp(unidade, "cm") == 0 || strcmp(unidade, "CM") == 0) {
            return valor / 100;
        } else if (strcmp(unidade, "m") == 0 || strcmp(unidade, "M") == 0) {
            return valor;
        }
    } else {
        if (sscanf(trimmed, "%f", &valor) == 1) {
            if (valor > 10) {
                return valor / 100;
            }
            return valor;
        }
    }
    free(trimmed);
    return -1;
}

float converter_peso(const char *input) {
    float valor;
    char unidade[10] = "";
    char *trimmed = strdup(input);
    char *end = trimmed + strlen(trimmed) - 1;
    while(end > trimmed && isspace(*end)) end--;
    *(end + 1) = '\0';
    if (sscanf(trimmed, "%f %s", &valor, unidade) == 2) {
        if (strcmp(unidade, "g") == 0 || strcmp(unidade, "G") == 0) {
            return valor / 1000;
        } else if (strcmp(unidade, "kg") == 0 || strcmp(unidade, "KG") == 0) {
            return valor;
        }
    } else {
        if (sscanf(trimmed, "%f", &valor) == 1) {
            if (valor > 1000) {
                return valor / 1000;
            }
            return valor;
        }
    }
    free(trimmed);
    return -1;
}

float calcular_imc(float peso, float altura) {
    return peso / (altura * altura);
}

float calcular_percentual_gordura(float imc, int idade, char genero) {
    float percentual;
    if (genero == 'M' || genero == 'm') {
        percentual = (1.2 * imc) + (0.23 * idade) - 16.2;
    } else {
        percentual = (1.2 * imc) + (0.23 * idade) - 5.4;
    }
    return percentual;
}

float calcular_massa_magra(float peso, float percentual_gordura) {
    return peso * (1 - (percentual_gordura / 100));
}

void classificar_composicao_corporal(float imc, float percentual_gordura, char genero) {
    printf("\n=== Análise de Composição Corporal ===\n");
    printf("IMC: %.2f - ", imc);
    if (imc < 18.5) {
        printf("Abaixo do peso\n");
    } else if (imc < 25) {
        printf("Peso normal\n");
    } else if (imc < 30) {
        printf("Sobrepeso\n");
    } else if (imc < 35) {
        printf("Obesidade Grau I\n");
    } else if (imc < 40) {
        printf("Obesidade Grau II\n");
    } else {
        printf("Obesidade Grau III\n");
    }
    printf("Percentual de Gordura: %.1f%% - ", percentual_gordura);
    if (genero == 'M' || genero == 'm') {
        if (percentual_gordura < 6) {
            printf("Gordura Essencial\n");
        } else if (percentual_gordura < 14) {
            printf("Atleta\n");
        } else if (percentual_gordura < 18) {
            printf("Fitness\n");
        } else if (percentual_gordura < 25) {
            printf("Aceitável\n");
        } else {
            printf("Obeso\n");
        }
    } else {
        if (percentual_gordura < 14) {
            printf("Gordura Essencial\n");
        } else if (percentual_gordura < 21) {
            printf("Atleta\n");
        } else if (percentual_gordura < 25) {
            printf("Fitness\n");
        } else if (percentual_gordura < 32) {
            printf("Aceitável\n");
        } else {
            printf("Obesa\n");
        }
    }
}

float calcular_tmb(float peso, float altura, int idade, char genero) {
    if (genero == 'M' || genero == 'm') {
        return 66 + (13.7 * peso) + (5 * altura * 100) - (6.8 * idade);
    } else {
        return 655 + (9.6 * peso) + (1.8 * altura * 100) - (4.7 * idade);
    }
}

float calcular_dosagem(float peso, int idade, float creatinina) {
    float dosagem_base = peso * 0.5;
    if (idade > 65) {
        dosagem_base *= 0.8;
    }
    if (creatinina > 1.5) {
        dosagem_base *= 0.7;
    }
    return dosagem_base;
}

int main() {
    int opcao;
    float peso, altura, imc, tmb, dosagem, percentual_gordura, massa_magra;
    int idade;
    char genero;
    float creatinina;
    char input[50];

    printf("============ Calculadora de Saúde ============\n");
    while (1) {
        printf("\nEscolha uma opção:\n");
        printf("1. Análise de Composição Corporal\n");
        printf("2. Calcular TMB (Taxa Metabólica Basal)\n");
        printf("3. Calcular Dosagem de Medicamento\n");
        printf("0. Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        getchar();

        if (opcao == 0) break;

        switch (opcao) {
            case 1:
                printf("\n--- Análise de Composição Corporal ---\n");
                while (1) {
                    printf("Digite o peso (kg ou g): ");
                    fgets(input, sizeof(input), stdin);
                    input[strcspn(input, "\n")] = '\0';
                    peso = converter_peso(input);
                    if (peso > 0 && peso < 500) {
                        break;
                    }
                    printf("Peso inválido! Digite um valor entre 0 e 500 kg.\n");
                }
                while (1) {
                    printf("Digite a altura (m ou cm): ");
                    fgets(input, sizeof(input), stdin);
                    input[strcspn(input, "\n")] = '\0';
                    altura = converter_altura(input);
                    if (altura > 0 && altura < 3) {
                        break;
                    }
                    printf("Altura inválida! Digite um valor entre 0 e 3 metros.\n");
                }
                printf("Digite a idade: ");
                scanf("%d", &idade);
                printf("Digite o gênero (M/F): ");
                scanf(" %c", &genero);
                imc = calcular_imc(peso, altura);
                percentual_gordura = calcular_percentual_gordura(imc, idade, genero);
                massa_magra = calcular_massa_magra(peso, percentual_gordura);
                classificar_composicao_corporal(imc, percentual_gordura, genero);
                printf("\nMassa Magra: %.1f kg", massa_magra);
                printf("\n\nObservação: Para atletas e praticantes de musculação,");
                printf("\no IMC pode não refletir adequadamente a composição corporal.");
                printf("\nNestes casos, o percentual de gordura e a massa magra");
                printf("\nsão indicadores mais precisos da condição física.");
                break;

            case 2:
                printf("\n--- Cálculo de TMB ---\n");
                while (1) {
                    printf("Digite o peso (kg ou g): ");
                    fgets(input, sizeof(input), stdin);
                    input[strcspn(input, "\n")] = '\0';
                    peso = converter_peso(input);
                    if (peso > 0 && peso < 500) {
                        break;
                    }
                    printf("Peso inválido! Digite um valor entre 0 e 500 kg.\n");
                }
                while (1) {
                    printf("Digite a altura (m ou cm): ");
                    fgets(input, sizeof(input), stdin);
                    input[strcspn(input, "\n")] = '\0';
                    altura = converter_altura(input);
                    if (altura > 0 && altura < 3) {
                        break;
                    }
                    printf("Altura inválida! Digite um valor entre 0 e 3 metros.\n");
                }
                printf("Digite a idade: ");
                scanf("%d", &idade);
                printf("Digite o gênero (M/F): ");
                scanf(" %c", &genero);
                tmb = calcular_tmb(peso, altura, idade, genero);
                printf("\nSua Taxa Metabólica Basal é: %.2f kcal/dia", tmb);
                break;

            case 3:
                printf("\n--- Cálculo de Dosagem ---\n");
                while (1) {
                    printf("Digite o peso (kg ou g): ");
                    fgets(input, sizeof(input), stdin);
                    input[strcspn(input, "\n")] = '\0';
                    peso = converter_peso(input);
                    if (peso > 0 && peso < 500) {
                        break;
                    }
                    printf("Peso inválido! Digite um valor entre 0 e 500 kg.\n");
                }
                printf("Digite a idade: ");
                scanf("%d", &idade);
                printf("Digite o nível de creatinina (mg/dL): ");
                scanf("%f", &creatinina);
                dosagem = calcular_dosagem(peso, idade, creatinina);
                printf("\nDosagem recomendada: %.2f mg", dosagem);
                break;

            default:
                printf("\nOpção inválida!\n");
        }
    }

    return 0;
} 
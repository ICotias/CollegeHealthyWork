#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_REGISTROS 100

typedef struct {
    int frequencia_cardiaca;
    int pressao_sistolica;
    int pressao_diastolica;
    float temperatura;
    int saturacao_oxigenio;
    time_t timestamp;
} DadosVitais;

DadosVitais gerar_dados_simulados(void) {
    DadosVitais dados;
    
    dados.frequencia_cardiaca = 60 + rand() % 40;  // 60-100 bpm
    dados.pressao_sistolica = 110 + rand() % 30;   // 110-140 mmHg
    dados.pressao_diastolica = 60 + rand() % 20;   // 60-80 mmHg
    dados.temperatura = 36.5 + (rand() % 10) / 10.0;  // 36.5-37.5 °C
    dados.saturacao_oxigenio = 95 + rand() % 5;    // 95-100%
    dados.timestamp = time(NULL);
    
    return dados;
}

void verificar_alertas(DadosVitais dados) {
    printf("\n=== Verificação de Alertas ===\n");
    
    if (dados.frequencia_cardiaca < 60) {
        printf("ALERTA: Frequência cardíaca baixa (%d bpm)\n", dados.frequencia_cardiaca);
    } else if (dados.frequencia_cardiaca > 100) {
        printf("ALERTA: Frequência cardíaca alta (%d bpm)\n", dados.frequencia_cardiaca);
    }
    
    if (dados.pressao_sistolica < 90 || dados.pressao_diastolica < 60) {
        printf("ALERTA: Pressão arterial baixa (%d/%d mmHg)\n", 
               dados.pressao_sistolica, dados.pressao_diastolica);
    } else if (dados.pressao_sistolica > 140 || dados.pressao_diastolica > 90) {
        printf("ALERTA: Pressão arterial alta (%d/%d mmHg)\n", 
               dados.pressao_sistolica, dados.pressao_diastolica);
    }
    
    if (dados.temperatura < 36.0) {
        printf("ALERTA: Temperatura baixa (%.1f °C)\n", dados.temperatura);
    } else if (dados.temperatura > 37.5) {
        printf("ALERTA: Temperatura alta (%.1f °C)\n", dados.temperatura);
    }
    
    if (dados.saturacao_oxigenio < 95) {
        printf("ALERTA: Saturação de oxigênio baixa (%d%%)\n", dados.saturacao_oxigenio);
    }
}

void calcular_medias(DadosVitais *dados, int n_registros) {
    float media_fc = 0, media_pa_sis = 0, media_pa_dia = 0;
    float media_temp = 0, media_sat = 0;
    
    for (int i = 0; i < n_registros; i++) {
        media_fc += dados[i].frequencia_cardiaca;
        media_pa_sis += dados[i].pressao_sistolica;
        media_pa_dia += dados[i].pressao_diastolica;
        media_temp += dados[i].temperatura;
        media_sat += dados[i].saturacao_oxigenio;
    }
    
    printf("\n=== Médias dos Últimos %d Registros ===\n", n_registros);
    printf("Frequência Cardíaca: %.1f bpm\n", media_fc/n_registros);
    printf("Pressão Arterial: %.1f/%.1f mmHg\n", 
           media_pa_sis/n_registros, media_pa_dia/n_registros);
    printf("Temperatura: %.1f °C\n", media_temp/n_registros);
    printf("Saturação de Oxigênio: %.1f%%\n", media_sat/n_registros);
}

void identificar_tendencias(DadosVitais *dados, int n_registros) {
    printf("\n=== Análise de Tendências ===\n");
    
    int fc_tendencia = dados[n_registros-1].frequencia_cardiaca - dados[0].frequencia_cardiaca;
    if (abs(fc_tendencia) > 10) {
        printf("Tendência na Frequência Cardíaca: %s\n", 
               fc_tendencia > 0 ? "Aumentando" : "Diminuindo");
    }
    
    int pa_sis_tendencia = dados[n_registros-1].pressao_sistolica - dados[0].pressao_sistolica;
    if (abs(pa_sis_tendencia) > 10) {
        printf("Tendência na Pressão Sistólica: %s\n", 
               pa_sis_tendencia > 0 ? "Aumentando" : "Diminuindo");
    }
    
    float temp_tendencia = dados[n_registros-1].temperatura - dados[0].temperatura;
    if (fabsf(temp_tendencia) > 0.5) {
        printf("Tendência na Temperatura: %s\n", 
               temp_tendencia > 0 ? "Aumentando" : "Diminuindo");
    }
}

void exibir_dados_vitais(DadosVitais dados) {
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&dados.timestamp));
    
    printf("\n=== Dados Vitais (%s) ===\n", timestamp);
    printf("Frequência Cardíaca: %d bpm\n", dados.frequencia_cardiaca);
    printf("Pressão Arterial: %d/%d mmHg\n", 
           dados.pressao_sistolica, dados.pressao_diastolica);
    printf("Temperatura: %.1f °C\n", dados.temperatura);
    printf("Saturação de Oxigênio: %d%%\n", dados.saturacao_oxigenio);
}

int main(void) {
    DadosVitais registros[MAX_REGISTROS];
    int n_registros = 0;
    int opcao;
    
    srand(time(NULL));
    
    printf("============ Monitoramento de Dados Vitais ============\n");
    
    while (1) {
        printf("\nEscolha uma opção:\n");
        printf("1. Registrar novos dados vitais\n");
        printf("2. Exibir último registro\n");
        printf("3. Calcular médias\n");
        printf("4. Analisar tendências\n");
        printf("0. Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        getchar();
        
        if (opcao == 0) break;
        
        switch (opcao) {
            case 1:
                if (n_registros < MAX_REGISTROS) {
                    registros[n_registros] = gerar_dados_simulados();
                    exibir_dados_vitais(registros[n_registros]);
                    verificar_alertas(registros[n_registros]);
                    n_registros++;
                } else {
                    printf("\nLimite de registros atingido!\n");
                }
                break;
                
            case 2:
                if (n_registros > 0) {
                    exibir_dados_vitais(registros[n_registros-1]);
                    verificar_alertas(registros[n_registros-1]);
                } else {
                    printf("\nNenhum registro disponível!\n");
                }
                break;
                
            case 3:
                if (n_registros > 0) {
                    calcular_medias(registros, n_registros);
                } else {
                    printf("\nNenhum registro disponível!\n");
                }
                break;
                
            case 4:
                if (n_registros > 1) {
                    identificar_tendencias(registros, n_registros);
                } else {
                    printf("\nSão necessários pelo menos 2 registros para análise de tendências!\n");
                }
                break;
                
            default:
                printf("\nOpção inválida!\n");
        }
    }
    
    return 0;
}


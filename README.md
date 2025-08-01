# 🏥 Sistemas de Saúde em C - Projeto Joseph Healthy Work

> *"Porque a saúde é importante demais para deixar na mão de sistemas chatos!" 😄*

Olá! 👋 Este é meu projeto de sistemas de saúde desenvolvido em C. Aqui você encontra uma coleção de programas que simulam diferentes aspectos de um ambiente médico - desde triagem de pacientes até controle de estoque de medicamentos.

## 🎯 O que tem aqui?

### 1. **triagem.c** - O "Detetive de Sintomas" 🔍
- Valida se o paciente é real (não um robô disfarçado 😅)
- Coleta dados vitais como se fosse um médico muito atento
- Identifica onde dói (e dói mesmo! 😰)
- Classifica o risco com cores (tipo semáforo, mas mais sério)
- Trata gestantes e idosos com carinho especial ❤️

### 2. **calculadora_saude.c** - A "Calculadora do Dr. Cálculo" 🧮
- Calcula IMC (aquele índice que todo mundo tem medo 😅)
- Calcula TMB (Taxa Metabólica Basal - o quanto seu corpo gasta só existindo)
- Analisa composição corporal (para atletas e não-atletas)
- Calcula dosagem de remédios (sem overdose, prometo! 💊)
- Classifica percentual de gordura (spoiler: nem sempre é ruim!)

### 3. **monitoramento_vitais.c** - O "Vigia da Saúde" 👀
- Gera dados vitais simulados (tipo videogame, mas médico)
- Armazena tudo em vetores (organização é tudo!)
- Verifica alertas médicos (quando algo não está legal)
- Calcula médias (estatística é vida!)
- Analisa tendências (para ver se está melhorando ou piorando)

### 4. **agendamento_consultas.c** - O "Agenda de Consultas" 📅
- Cadastra pacientes (sem perder ninguém!)
- Lista profissionais médicos (todos muito competentes)
- Agenda consultas (sem conflitos de horário)
- Verifica se já tem consulta marcada (evita confusão)
- Lista tudo bonitinho (organização é fundamental!)

### 5. **fila.c** - O "Gerenciador de Fila" 🚶‍♂️
- Implementa fila com prioridade (emergência sempre primeiro!)
- Três tipos de consulta: Retorno, Primeira Consulta, Emergência
- Prioriza emergências automaticamente (vida em primeiro lugar!)
- Interface para adicionar e atender pacientes
- Mostra a fila atual (para ninguém se perder)

### 6. **procurar_remedios.c** - O "Farmacêutico Digital" 💊
- Cadastra medicamentos (sem perder nenhum!)
- Controla entrada e saída de estoque (controle total!)
- Verifica saldo em tempo real (sem surpresas!)
- Lista medicamentos cadastrados (tudo organizado!)
- Sistema de códigos SKU (tipo código de barras, mas mais simples)

## 🚀 Como usar essa bagunça toda?

### Primeiro, compile tudo (se não compilar, não funciona 😅):
```bash
# Compilar todos os programas (um por vez, com paciência!)
gcc triagem.c -o triagem
gcc calculadora_saude.c -o calculadora_saude -lm
gcc monitoramento_vitais.c -o monitoramento_vitais
gcc agendamento_consultas.c -o agendamento_consultas
gcc fila.c -o fila
gcc procurar_remedios.c -o procurar_remedios
```

### Depois, execute o que quiser:
```bash
# Escolha seu programa favorito!
./triagem              # Para triagem de pacientes
./calculadora_saude    # Para cálculos de saúde
./monitoramento_vitais # Para monitorar dados vitais
./agendamento_consultas # Para agendar consultas
./fila                 # Para gerenciar fila
./procurar_remedios    # Para controlar estoque
```

## 🎨 Funcionalidades Legais

### Sistema de Triagem (o mais sério 😄)
- **Validação robusta** (não aceita qualquer coisa!)
- **Classificação de risco** (cores que salvam vidas!)
- **Tratamento especial** para gestantes e idosos (carinho extra!)
- **Interface intuitiva** (até sua avó consegue usar!)

### Calculadora de Saúde (a mais matemática 🧮)
- **Cálculos médicos** precisos (sem erro de arredondamento!)
- **Análise de composição corporal** (para atletas e sedentários!)
- **Estimativa de dosagem** (sem overdose, prometo!)
- **Classificação de gordura** (spoiler: nem sempre é ruim!)

### Monitoramento de Dados Vitais (o mais tecnológico 🤖)
- **Geração de dados simulados** (tipo videogame médico!)
- **Sistema de alertas** (quando algo não está legal!)
- **Análise de tendências** (para ver se está melhorando!)
- **Cálculo de médias** (estatística é vida!)

### Sistema de Agendamento (o mais organizado 📅)
- **Controle de conflitos** (sem consulta dupla!)
- **Verificação de pacientes** (não perde ninguém!)
- **Lista de profissionais** (todos muito competentes!)
- **Interface amigável** (até criança consegue usar!)

### Sistema de Fila (o mais justo ⚖️)
- **Priorização automática** (emergência sempre primeiro!)
- **Três tipos** de consulta (organização é tudo!)
- **Interface interativa** (fácil de usar!)
- **Visualização clara** (não perde ninguém!)

### Controle de Estoque (o mais organizado 📦)
- **Sistema de códigos SKU** (tipo código de barras!)
- **Controle de entrada/saída** (nada se perde!)
- **Verificação de saldo** (sem surpresas!)
- **Listagem organizada** (tudo no lugar!)

## 🛠️ O que você precisa?

- **Compilador C** (GCC ou Clang - qualquer um serve!)
- **Sistema operacional** (Unix/Linux/macOS - Windows também funciona!)
- **Biblioteca matemática** (para a calculadora - ela é exigente! 😅)

## 🔧 Melhorias que fiz (porque sou perfeccionista 😄)

- **Tratamento de erros** robusto (não trava por qualquer coisa!)
- **Validação de entrada** (não aceita qualquer bobagem!)
- **Interface amigável** (até sua avó consegue usar!)
- **Código modular** (organizado e bonito!)
- **Documentação** clara (porque código sem documentação é caos!)

## 📝 Licença

Este projeto é de uso educacional e demonstrativo. Pode usar, modificar, melhorar... só não quebre nada! 😄

## 👨‍💻 Sobre o Autor

Desenvolvi isso como parte dos meus estudos em programação C para sistemas de saúde. Porque a saúde é importante demais para deixar na mão de sistemas chatos! 

**PS:** Se encontrar algum bug, não se preocupe - até os melhores programadores cometem erros! 😅

---

*"Código bem escrito é como uma boa receita médica: clara, precisa e que funciona!"* 🏥✨ 
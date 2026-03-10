# Simulação de Agente Aspirador Inteligente

Este repositório contém o código-fonte de um **Agente Inteligente** desenvolvido em C, capaz de navegar em ambientes complexos. O projeto explora conceitos de **Agentes Reflexivos Baseados em Modelo**.

## Diferenciais do Projeto
Diferente de um agente reflexivo simples, este robô utiliza uma **Marcação de Trilha (Memória de Estado)**. Isso permite que ele:
- Evite loops infinitos em áreas já limpas ou exploradas.
- Priorize a expansão para setores desconhecidos (.).
- Otimize o uso da bateria (limitada a 100 unidades).


## Regras de Decisão
O comportamento do robô é regido por uma hierarquia de prioridades:
1. **Limpeza:** Se o local atual está sujo (`*`), limpa imediatamente.
2. **Reatividade:** Se houver sujeira nos vizinhos, move-se para lá.
3. **Exploração:** Se não houver sujeira próxima, prioriza o movimento para áreas não exploradas (.) em vez de trilhas já percorridas (-).


## Como rodar
1. Compile: `gcc robo_final.c -o robo`
2. Execute: `./robo < mapa.txt`
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct { int r, c; } Ponto;
typedef enum { LIMPAR, MOVER_N, MOVER_S, MOVER_L, MOVER_O, FICAR } Acao;

typedef struct {
    int N, M, T;
    char **g;
    Ponto pos;
    int sujeira_total;
} Mapa;

int eh_valido(Mapa *m, int r, int c) {
    return (r >= 0 && r < m->N && c >= 0 && c < m->M && m->g[r][c] != '#');
}

void imprimir_mapa(Mapa *m) {
    for (int i = 0; i < m->N; i++) {
        for (int j = 0; j < m->M; j++) {
            if (i == m->pos.r && j == m->pos.c) printf("R ");
            else printf("%c ", m->g[i][j]);
        }
        printf("\n");
    }
}

Acao decide_marcador(Mapa *m, char *motivo) {
    int r = m->pos.r;
    int c = m->pos.c;

    if (m->g[r][c] == '*') {
        strcpy(motivo, "Regra 1: Celula suja -> LIMPAR");
        return LIMPAR;
    }

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, 1, -1};
    Acao direcoes[] = {MOVER_N, MOVER_S, MOVER_L, MOVER_O};

    for (int i = 0; i < 4; i++) {
        if (eh_valido(m, r + dr[i], c + dc[i]) && m->g[r + dr[i]][c + dc[i]] == '*') {
            strcpy(motivo, "Regra 2: Sujeira vizinha detectada");
            return direcoes[i];
        }
    }

    for (int i = 0; i < 4; i++) {
        if (eh_valido(m, r + dr[i], c + dc[i]) && m->g[r + dr[i]][c + dc[i]] == '.') {
            strcpy(motivo, "Regra 3: Explorando area nao visitada (.)");
            return direcoes[i];
        }
    }

    for (int i = 0; i < 4; i++) {
        if (eh_valido(m, r + dr[i], c + dc[i])) {
            strcpy(motivo, "Regra 4: Retornando por caminho conhecido (-)");
            return direcoes[i];
        }
    }

    return FICAR;
}

int main() {
    int modo_passo = 0;
    FILE *keyboard = fopen("CON", "r");
    if (keyboard) {
        fprintf(stderr, "Deseja modo passo-a-passo? (1=sim, 0=nao): ");
        fscanf(keyboard, "%d", &modo_passo);
        fclose(keyboard);
    }

    Mapa m;
    if (scanf("%d %d %d", &m.N, &m.M, &m.T) != 3) return 1;

    m.g = (char **)malloc(m.N * sizeof(char *));
    m.sujeira_total = 0;

    for (int i = 0; i < m.N; i++) {
        m.g[i] = (char *)malloc((m.M + 1) * sizeof(char));
        for (int j = 0; j < m.M; j++) {
            char c;
            do { c = fgetc(stdin); } while (c == ' ' || c == '\n' || c == '\r' || c == '\t');
            m.g[i][j] = c;
            if (m.g[i][j] == 'S') { m.pos.r = i; m.pos.c = j; m.g[i][j] = '-'; }
            if (m.g[i][j] == '*') m.sujeira_total++;
        }
    }

    int passos = 0, limpezas = 0, bloqueios = 0, riscos = 0, bateria = 100;
    int sujeira_ini = m.sujeira_total;
    clock_t inicio = clock();

    while (passos < m.T && m.sujeira_total > 0 && bateria > 0) {
        char motivo[100];
        Acao ac = decide_marcador(&m, motivo);
        
        if (modo_passo) {
            printf("\033[H\033[J");
            printf("Passo: %d | Bateria: %d | Restante: %d\n", passos+1, bateria, m.sujeira_total);
            imprimir_mapa(&m);
            printf("Decisao: %s\n", motivo);
            FILE *kb = fopen("CON", "r");
            if(kb) { fgetc(kb); fclose(kb); }
        }

        if (ac == LIMPAR) {
            m.g[m.pos.r][m.pos.c] = '-';
            m.sujeira_total--;
            limpezas++;
            bateria -= 2;
        } else if (ac != FICAR) {
            int dr = 0, dc = 0;
            if (ac == MOVER_N) dr = -1;
            else if (ac == MOVER_S) dr = 1;
            else if (ac == MOVER_L) dc = 1;
            else if (ac == MOVER_O) dc = -1;

            if (eh_valido(&m, m.pos.r + dr, m.pos.c + dc)) {
                if (m.g[m.pos.r][m.pos.c] == '.') m.g[m.pos.r][m.pos.c] = '-';
                m.pos.r += dr; m.pos.c += dc;
                bateria -= 1;
                if (m.g[m.pos.r][m.pos.c] == '!') riscos++;
            } else {
                bloqueios++;
                bateria -= 1;
            }
        }
        passos++;
    }

    double tempo_total = (double)(clock() - inicio) / CLOCKS_PER_SEC;

    printf("\n=== METRICAS FINAIS ===\n");
    printf("Passos: %d | Bateria: %d\n", passos, (bateria < 0 ? 0 : bateria));
    printf("Limpezas: %d | Bloqueios: %d\n", limpezas, bloqueios);
    printf("Vezes em Risco (!): %d\n", riscos);
    printf("Sujeira Inicial: %d | Restante: %d\n", sujeira_ini, m.sujeira_total);
    printf("Percentual Removido: %.2f%%\n", (sujeira_ini > 0) ? ((double)limpezas/sujeira_ini)*100 : 100.0);
    printf("Tempo CPU: %.4f s\n", tempo_total);

    if (bateria <= 0) printf("Status: O robo desligou (Bateria Esgotada).\n");
    else if (m.sujeira_total == 0) printf("Status: Limpeza concluida com sucesso!\n");
    else printf("Status: Tempo limite (T) atingido.\n");

    return 0;
}
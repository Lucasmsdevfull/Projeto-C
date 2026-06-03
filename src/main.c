#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TAM 8

typedef struct {
    char jogador1[50];
    char jogador2[50];
    int capturasJ1;
    int capturasJ2;
} Partida;

char tabuleiro[TAM][TAM];
Partida partida;

void inicializarTabuleiro();
void desenharTabuleiro();
void moverPeca(int turno);
int verificarMovimento(int origemL, int origemC, int destinoL, int destinoC, int turno);
void salvarHistorico();
void verificarVencedor();

int main() {

    int turno = 1;
    int opcao;

    printf("=====================================\n");
    printf("        JOGO DE DAMAS EM C           \n");
    printf("=====================================\n\n");

    printf("Nome Jogador 1 (O): ");
    fgets(partida.jogador1, 50, stdin);
    partida.jogador1[strcspn(partida.jogador1, "\n")] = 0;

    printf("Nome Jogador 2 (X): ");
    fgets(partida.jogador2, 50, stdin);
    partida.jogador2[strcspn(partida.jogador2, "\n")] = 0;

    partida.capturasJ1 = 0;
    partida.capturasJ2 = 0;

    inicializarTabuleiro();

    while (1) {

        system("cls");

        desenharTabuleiro();

        if (turno == 1)
            printf("\nTurno de %s (O)\n", partida.jogador1);
        else
            printf("\nTurno de %s (X)\n", partida.jogador2);

        moverPeca(turno);

        verificarVencedor();

        if (turno == 1)
            turno = 2;
        else
            turno = 1;
    }

    return 0;
}

void inicializarTabuleiro() {

    int i, j;

    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {

            if ((i + j) % 2 == 0)
                tabuleiro[i][j] = '#';
            else
                tabuleiro[i][j] = ' ';
        }
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < TAM; j++) {
            if ((i + j) % 2 != 0)
                tabuleiro[i][j] = 'O';
        }
    }

    for (i = 5; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            if ((i + j) % 2 != 0)
                tabuleiro[i][j] = 'X';
        }
    }
}

void desenharTabuleiro() {

    int i, j;

    printf("\n");
    printf("    0   1   2   3   4   5   6   7\n");

    for (i = 0; i < TAM; i++) {

        printf(" %d ", i);

        for (j = 0; j < TAM; j++) {
            printf("[%c]", tabuleiro[i][j]);
        }

        printf("\n");
    }

    printf("\nCapturas %s: %d", partida.jogador1, partida.capturasJ1);
    printf("\nCapturas %s: %d\n", partida.jogador2, partida.capturasJ2);
}

void moverPeca(int turno) {

    int origemL, origemC;
    int destinoL, destinoC;

    printf("\nLinha origem: ");
    scanf("%d", &origemL);

    printf("Coluna origem: ");
    scanf("%d", &origemC);

    printf("Linha destino: ");
    scanf("%d", &destinoL);

    printf("Coluna destino: ");
    scanf("%d", &destinoC);

    if (!verificarMovimento(origemL, origemC, destinoL, destinoC, turno)) {
        printf("\nMovimento invalido!\n");
        system("pause");
        return;
    }

    char peca = tabuleiro[origemL][origemC];

    int diferencaLinha = destinoL - origemL;
    int diferencaColuna = destinoC - origemC;

    if (abs(diferencaLinha) == 2 && abs(diferencaColuna) == 2) {

        int meioL = (origemL + destinoL) / 2;
        int meioC = (origemC + destinoC) / 2;

        if (turno == 1 && tabuleiro[meioL][meioC] == 'X') {
            tabuleiro[meioL][meioC] = ' ';
            partida.capturasJ1++;
        }

        if (turno == 2 && tabuleiro[meioL][meioC] == 'O') {
            tabuleiro[meioL][meioC] = ' ';
            partida.capturasJ2++;
        }
    }

    tabuleiro[destinoL][destinoC] = peca;
    tabuleiro[origemL][origemC] = ' ';
}

int verificarMovimento(int origemL, int origemC, int destinoL, int destinoC, int turno) {

    if (origemL < 0 || origemL >= TAM || destinoL < 0 || destinoL >= TAM)
        return 0;

    if (origemC < 0 || origemC >= TAM || destinoC < 0 || destinoC >= TAM)
        return 0;

    if (tabuleiro[destinoL][destinoC] != ' ')
        return 0;

    if (turno == 1 && tabuleiro[origemL][origemC] != 'O')
        return 0;

    if (turno == 2 && tabuleiro[origemL][origemC] != 'X')
        return 0;

    int diferencaLinha = destinoL - origemL;
    int diferencaColuna = destinoC - origemC;

    if (abs(diferencaColuna) != abs(diferencaLinha))
        return 0;

    if (turno == 1 && diferencaLinha <= 0)
        return 0;

    if (turno == 2 && diferencaLinha >= 0)
        return 0;

    if (abs(diferencaLinha) == 1)
        return 1;

    if (abs(diferencaLinha) == 2) {

        int meioL = (origemL + destinoL) / 2;
        int meioC = (origemC + destinoC) / 2;

        if (turno == 1 && tabuleiro[meioL][meioC] == 'X')
            return 1;

        if (turno == 2 && tabuleiro[meioL][meioC] == 'O')
            return 1;
    }

    return 0;
}

void verificarVencedor() {

    int pecasO = 0;
    int pecasX = 0;

    int i, j;

    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {

            if (tabuleiro[i][j] == 'O')
                pecasO++;

            if (tabuleiro[i][j] == 'X')
                pecasX++;
        }
    }

    if (pecasO == 0 || pecasX == 0) {

        system("cls");

        printf("====================================\n");
        printf("           FIM DE JOGO             \n");
        printf("====================================\n\n");

        if (pecasO == 0)
            printf("VENCEDOR: %s\n", partida.jogador2);
        else
            printf("VENCEDOR: %s\n", partida.jogador1);

        salvarHistorico();

        system("pause");
        exit(0);
    }
}

void salvarHistorico() {

    FILE *arquivo;

    arquivo = fopen("historico.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao salvar historico!\n");
        return;
    }

    fprintf(arquivo, "===============================\n");
    fprintf(arquivo, "Jogador 1: %s\n", partida.jogador1);
    fprintf(arquivo, "Jogador 2: %s\n", partida.jogador2);
    fprintf(arquivo, "Capturas J1: %d\n", partida.capturasJ1);
    fprintf(arquivo, "Capturas J2: %d\n", partida.capturasJ2);

    if (partida.capturasJ1 > partida.capturasJ2)
        fprintf(arquivo, "Vencedor: %s\n", partida.jogador1);
    else
        fprintf(arquivo, "Vencedor: %s\n", partida.jogador2);

    fprintf(arquivo, "===============================\n\n");

    fclose(arquivo);
}

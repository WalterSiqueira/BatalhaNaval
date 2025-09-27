#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM 5
#define NAVIOS 3

void inicializarTabuleiro(char tab[TAM][TAM]) {
    for (int i = 0; i < TAM; i++)
        for (int j = 0; j < TAM; j++)
            tab[i][j] = '~'; // água
}

void posicionarNavios(int navios[TAM][TAM]) {
    int colocados = 0;
    while (colocados < NAVIOS) {
        int linha = rand() % TAM;
        int coluna = rand() % TAM;
        if (navios[linha][coluna] == 0) {
            navios[linha][coluna] = 1; // navio
            colocados++;
        }
    }
}

void imprimirTabuleiro(char tab[TAM][TAM]) {
    printf("  ");
    for (int i = 0; i < TAM; i++)
        printf("%d ", i);
    printf("\n");

    for (int i = 0; i < TAM; i++) {
        printf("%d ", i);
        for (int j = 0; j < TAM; j++) {
            printf("%c ", tab[i][j]);
        }
        printf("\n");
    }
}

int contarNaviosLinha(int navios[TAM][TAM], int linha) {
    int count = 0;
    for (int i = 0; i < TAM; i++)
        if (navios[linha][i] == 1) count++;
    return count;
}

int contarNaviosColuna(int navios[TAM][TAM], int coluna) {
    int count = 0;
    for (int i = 0; i < TAM; i++)
        if (navios[i][coluna] == 1) count++;
    return count;
}

int main() {
    char tabuleiro[TAM][TAM];
    int navios[TAM][TAM] = {0};
    int acertos = 0;
    int linha, coluna;

    srand(time(NULL));

    inicializarTabuleiro(tabuleiro);
    posicionarNavios(navios);

    printf("=== BATALHA NAVAL ===\n");

    while (acertos < NAVIOS) {
        imprimirTabuleiro(tabuleiro);

        printf("Digite linha e coluna (0-%d): ", TAM-1);
        scanf("%d %d", &linha, &coluna);

        if (linha < 0 || linha >= TAM || coluna < 0 || coluna >= TAM) {
            printf("Coordenadas invalidas!\n");
            continue;
        }

        if (navios[linha][coluna] == 1) {
            printf("Acertou!\n");
            tabuleiro[linha][coluna] = 'X';
            navios[linha][coluna] = 0; // navio destruído
            acertos++;
        } else {
            printf("Errou!\n");
            tabuleiro[linha][coluna] = 'O';
        }

        printf("Dica: Navios na linha %d: %d\n", linha, contarNaviosLinha(navios, linha));
        printf("Dica: Navios na coluna %d: %d\n", coluna, contarNaviosColuna(navios, coluna));
    }

    printf("Parabéns! Você afundou todos os navios!\n");
    imprimirTabuleiro(tabuleiro);

    return 0;
}

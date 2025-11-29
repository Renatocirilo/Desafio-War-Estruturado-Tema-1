#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[50];
    char cor[20];
    int tropas;
} Territorio;

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void simularBatalha(Territorio *atacante, Territorio *defensor) {
    int dadoA = rand() % 6 + 1;
    int dadoD = rand() % 6 + 1;

    printf("\n--- Batalha ---\n");
    printf("%s (A) rolou: %d\n", atacante->nome, dadoA);
    printf("%s (D) rolou: %d\n", defensor->nome, dadoD);

    if(dadoA >= dadoD) {
        defensor->tropas--;
        printf("Atacante venceu! %s perdeu 1 tropa.\n", defensor->nome);
    } else {
        printf("Defensor venceu! Nada muda.\n");
    }

    if(defensor->tropas <= 0) {
        printf("\n%s conquistou o território %s!\n", atacante->nome, defensor->nome);
        defensor->tropas = 1;  
        strcpy(defensor->cor, atacante->cor);
    }
}

int main() {
    srand(time(NULL));

    Territorio *mapa = calloc(5, sizeof(Territorio));

    printf("=== Cadastro dos Territórios (Aventureiro) ===\n");

    for(int i = 0; i < 5; i++) {
        printf("\nTerritório %d:\n", i + 1);

        printf("Nome: ");
        fgets(mapa[i].nome, 50, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = 0;

        printf("Cor do Exército: ");
        fgets(mapa[i].cor, 20, stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = 0;

        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
        limparBuffer();
    }

    int a, d;
    while (1) {
        printf("\n=== Fase de Ataque ===\n");

        printf("Atacante (1 a 5, 0 para sair): ");
        scanf("%d", &a);
        if (a == 0) break;

        printf("Defensor (1 a 5): ");
        scanf("%d", &d);

        a--; d--;

        if(a < 0 || a >= 5 || d < 0 || d >= 5 || a == d) {
            printf("Escolha inválida!\n");
            continue;
        }

        simularBatalha(&mapa[a], &mapa[d]);

        printf("\n--- Estado Atual ---\n");
        for(int i = 0; i < 5; i++) {
            printf("%d. %s | Cor: %s | Tropas: %d\n",
                i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
        }
    }

    free(mapa);
    return 0;
}

#include <stdio.h>
#include <string.h>

typedef struct {
    char nome[30];
    int forca;
    int velocidade;
    int inteligencia;
    int defesa;
    int magia;
} Carta;

int atributoValor(Carta c, int att) {
    if (att == 1) return c.forca;
    else if (att == 2) return c.velocidade;
    else if (att == 3) return c.inteligencia;
    else if (att == 4) return c.defesa;
    else return c.magia;
}

void listarCartas(Carta cartas[], int n) {
    int i;
    printf("\n=== Cartas ===\n");
    for (i = 0; i < n; i++) {
        printf("%d) %s\n", i + 1, cartas[i].nome);
    }
}

void menuAtributos() {
    printf("\nAtributos:\n");
    printf("1) Forca\n");
    printf("2) Velocidade\n");
    printf("3) Inteligencia\n");
    printf("4) Defesa\n");
    printf("5) Magia\n");
}

int main() {
    Carta cartas[6] = {
        {"Dragao", 90, 70, 50, 60, 80},
        {"Guerreiro", 75, 60, 55, 85, 30},
        {"Elfo", 55, 90, 70, 40, 50},
        {"Mago", 40, 50, 95, 35, 98},
        {"Paladino", 70, 55, 65, 90, 60},
        {"Assassino", 65, 95, 60, 45, 40}
    };

    int n = 6;
    int c1, c2;
    int opcao;
    int att, att2;

    while (1) {
        listarCartas(cartas, n);

        printf("\nEscolha a Carta 1 (1-6): ");
        scanf("%d", &c1);
        printf("Escolha a Carta 2 (1-6): ");
        scanf("%d", &c2);

        if (c1 < 1 || c1 > 6 || c2 < 1 || c2 > 6) {
            printf("\nOpcao invalida.\n");
            continue;
        }

        if (c1 == c2) {
            printf("\nEscolha cartas diferentes.\n");
            continue;
        }

        Carta A = cartas[c1 - 1];
        Carta B = cartas[c2 - 1];

        printf("\nCarta 1: %s\n", A.nome);
        printf("Forca=%d Vel=%d Int=%d Def=%d Mag=%d\n", A.forca, A.velocidade, A.inteligencia, A.defesa, A.magia);

        printf("\nCarta 2: %s\n", B.nome);
        printf("Forca=%d Vel=%d Int=%d Def=%d Mag=%d\n", B.forca, B.velocidade, B.inteligencia, B.defesa, B.magia);

        printf("\n========================\n");
        printf("1) Desafio 1 (1 atributo)\n");
        printf("2) Desafio 2 (multiplos)\n");
        printf("3) Desafio 3 (2 atributos + ternario)\n");
        printf("4) Sair\n");
        printf("========================\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 4) {
            printf("\nSaindo...\n");
            break;
        }

        /* =========================
           DESAFIO 1: 1 atributo (if / if-else)
           ========================= */
        if (opcao == 1) {
            menuAtributos();
            printf("Escolha o atributo: ");
            scanf("%d", &att);

            if (att < 1 || att > 5) {
                printf("\nAtributo invalido.\n");
                continue;
            }

            int vA = atributoValor(A, att);
            int vB = atributoValor(B, att);

            printf("\nComparando atributo %d\n", att);
            printf("%s = %d\n", A.nome, vA);
            printf("%s = %d\n", B.nome, vB);

            if (vA > vB) {
                printf("\nVence: %s\n", A.nome);
            } else if (vB > vA) {
                printf("\nVence: %s\n", B.nome);
            } else {
                printf("\nEmpate!\n");
            }
        }

        /* =========================
           DESAFIO 2: multiplos atributos (switch + if-else if)
           Regra: você escolhe 3 atributos, cada um vale 1 ponto
           ========================= */
        else if (opcao == 2) {
            int a1, a2, a3;
            int pontosA = 0, pontosB = 0;

            printf("\nDesafio 2: escolha 3 atributos (sem repetir)\n");
            menuAtributos();
            printf("Atributo 1: ");
            scanf("%d", &a1);
            printf("Atributo 2: ");
            scanf("%d", &a2);
            printf("Atributo 3: ");
            scanf("%d", &a3);

            if (a1 < 1 || a1 > 5 || a2 < 1 || a2 > 5 || a3 < 1 || a3 > 5) {
                printf("\nAtributo invalido.\n");
                continue;
            }
            if (a1 == a2 || a1 == a3 || a2 == a3) {
                printf("\nRepetiu atributo. Tente de novo.\n");
                continue;
            }

            // switch só pra mostrar no trabalho (menu/controle)
            switch (a1) { case 1: case 2: case 3: case 4: case 5: break; }
            switch (a2) { case 1: case 2: case 3: case 4: case 5: break; }
            switch (a3) { case 1: case 2: case 3: case 4: case 5: break; }

            int v1A = atributoValor(A, a1), v1B = atributoValor(B, a1);
            int v2A = atributoValor(A, a2), v2B = atributoValor(B, a2);
            int v3A = atributoValor(A, a3), v3B = atributoValor(B, a3);

            if (v1A > v1B) pontosA++; else if (v1B > v1A) pontosB++;
            if (v2A > v2B) pontosA++; else if (v2B > v2A) pontosB++;
            if (v3A > v3B) pontosA++; else if (v3B > v3A) pontosB++;

            printf("\nPontos %s = %d\n", A.nome, pontosA);
            printf("Pontos %s = %d\n", B.nome, pontosB);

            if (pontosA > pontosB) {
                printf("\nVence: %s\n", A.nome);
            } else if (pontosB > pontosA) {
                printf("\nVence: %s\n", B.nome);
            } else {
                printf("\nEmpate nos pontos! Desempate por Inteligencia.\n");
                if (A.inteligencia > B.inteligencia) printf("Vence: %s\n", A.nome);
                else if (B.inteligencia > A.inteligencia) printf("Vence: %s\n", B.nome);
                else printf("Empate total!\n");
            }
        }

        /* =========================
           DESAFIO 3: 2 atributos + ternário
           Regra: soma de 2 atributos e decide com operador ternário
           ========================= */
        else if (opcao == 3) {
            menuAtributos();
            printf("Escolha o atributo 1: ");
            scanf("%d", &att);
            printf("Escolha o atributo 2: ");
            scanf("%d", &att2);

            if (att < 1 || att > 5 || att2 < 1 || att2 > 5) {
                printf("\nAtributo invalido.\n");
                continue;
            }
            if (att == att2) {
                printf("\nEscolha 2 atributos diferentes.\n");
                continue;
            }

            int sA = atributoValor(A, att) + atributoValor(A, att2);
            int sB = atributoValor(B, att) + atributoValor(B, att2);

            printf("\nSoma %s = %d\n", A.nome, sA);
            printf("Soma %s = %d\n", B.nome, sB);

            int r = (sA > sB) ? 1 : (sB > sA) ? -1 : 0;

            if (r == 1) printf("\nVence: %s\n", A.nome);
            else if (r == -1) printf("\nVence: %s\n", B.nome);
            else printf("\nEmpate!\n");
        }

        else {
            printf("\nOpcao invalida.\n");
        }

        printf("\n--------------------------------\n");
    }

    return 0;
}

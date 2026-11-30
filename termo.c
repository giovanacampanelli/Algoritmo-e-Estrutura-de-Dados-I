#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO 6

int main() {

    const char *palavras[] = {
        "PRINTF", "RETURN", "ARRAYS", "DOUBLE", "SWITCH",
        "MATRIZ", "FWRITE", "FSCANF", "FCLOSE", "STRING",
        "EXTERN", "SIZEOF", "SIGNED", "ELSEIF"

    };
    int totalPalavras = sizeof(palavras) / sizeof(palavras[0]);

    char palavraSecreta[TAMANHO + 1];
    char tentativa[20];
    char resultado[TAMANHO];
    int usada[TAMANHO];
    int tentativasMaximas = 6;
    int tentativaAtual;
    int acertou = 0;
    int i, j, valida;

    srand((unsigned) time(NULL));
    strcpy(palavraSecreta, palavras[rand() % totalPalavras]);

    printf("==============================\n");
    printf("           TERMO C            \n");
    printf("==============================\n");
    printf("Adivinhe a palavra de %d letras.\n", TAMANHO);
    printf("Voce tem %d tentativas.\n\n", tentativasMaximas);
    printf("Legenda: [L] letra certa no lugar certo\n");
    printf("         (L) letra existe, mas em outro lugar\n");
    printf("          L  letra nao aparece na palavra\n\n");

    for (tentativaAtual = 1; tentativaAtual <= tentativasMaximas; tentativaAtual++) {
        printf("Tentativa %d: ", tentativaAtual);
        if (scanf("%19s", tentativa) != 1) {
            break; /* fim da entrada */
        }

        valida = 1;
        for (i = 0; tentativa[i] != '\0'; i++) {
            if (tentativa[i] >= 'a' && tentativa[i] <= 'z') {
                tentativa[i] = tentativa[i] - 'a' + 'A';
            }
            if (tentativa[i] < 'A' || tentativa[i] > 'Z') {
                valida = 0;
            }
        }

        if (strlen(tentativa) != TAMANHO || !valida) {
            printf("Digite uma palavra com exatamente %d letras (sem acentos).\n\n", TAMANHO);
            tentativaAtual--;
            continue;
        }

        for (i = 0; i < TAMANHO; i++) {
            usada[i] = 0;
            if (tentativa[i] == palavraSecreta[i]) {
                resultado[i] = 'V';
                usada[i] = 1;
            } else {
                resultado[i] = '-';
            }
        }

        for (i = 0; i < TAMANHO; i++) {
            if (resultado[i] == 'V') continue;
            for (j = 0; j < TAMANHO; j++) {
                if (!usada[j] && tentativa[i] == palavraSecreta[j]) {
                    resultado[i] = 'A';
                    usada[j] = 1;
                    break;
                }
            }
        }

        for (i = 0; i < TAMANHO; i++) {
            if (resultado[i] == 'V') {
                printf("[%c]", tentativa[i]);
            } else if (resultado[i] == 'A') {
                printf("(%c)", tentativa[i]);
            } else {
                printf(" %c ", tentativa[i]);
            }
        }
        printf("\n\n");

        if (strcmp(tentativa, palavraSecreta) == 0) {
            printf("Parabens! Voce acertou em %d tentativa(s)!\n", tentativaAtual);
            acertou = 1;
            break;
        }
    }

    if (acertou == 0) {
        printf("Suas tentativas acabaram. A palavra era %s.\n", palavraSecreta);
    }

    return 0;
}

/*
Para compilar:
    gcc termo.c -o termo.exe
    .\termo.exe
*/

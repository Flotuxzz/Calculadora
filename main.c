#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expressao.h"

int main() {
    char entrada[512];

    printf("=== AVALIADOR DE EXPRESSOES (TP03) ===\n\n");
    printf("Digite uma expressao POS-FIXA (ou 'sair' para encerrar):\n");

    while (1) {
        printf("\n> ");
        fgets(entrada, sizeof(entrada), stdin);

        // remover quebra de linha
        entrada[strcspn(entrada, "\n")] = 0;

        if (strcmp(entrada, "sair") == 0) {
            printf("Encerrando...\n");
            break;
        }

        // Converte para forma infixa
        char *infixa = getFormaInFixa(entrada);
        if (infixa == NULL) {
            printf("Erro ao converter expressao.\n");
            continue;
        }

        // Calcula valor
        float valor = getValorPosFixa(entrada);

        printf("\n--- Resultado ---\n");
        printf("Infixa: %s\n", infixa);
        printf("Valor : %.4f\n", valor);

        free(infixa);
    }

    return 0;
}

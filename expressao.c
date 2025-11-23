#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include "expressao.h"

// ---------------- PILHA DE STRINGS ----------------
typedef struct {
    char itens[100][512];
    int topo;
} PilhaStr;

void pushStr(PilhaStr *p, char *valor) {
    strcpy(p->itens[++p->topo], valor);
}

char *popStr(PilhaStr *p) {
    return p->itens[p->topo--];
}

// ---------------- PILHA DE NÚMEROS ----------------
typedef struct {
    float itens[100];
    int topo;
} PilhaNum;

void pushNum(PilhaNum *p, float v) {
    p->itens[++p->topo] = v;
}

float popNum(PilhaNum *p) {
    return p->itens[p->topo--];
}

// ------------------ FUNÇÃO AUXILIAR ------------------
int ehOperador(char *s) {
    return strcmp(s, "+") == 0 || strcmp(s, "-") == 0 ||
           strcmp(s, "*") == 0 || strcmp(s, "/") == 0 ||
           strcmp(s, "%") == 0 || strcmp(s, "^") == 0;
}

int ehFuncao(char *s) {
    return strcmp(s, "sen") == 0 || strcmp(s, "cos") == 0 ||
           strcmp(s, "tg") == 0  || strcmp(s, "log") == 0 ||
           strcmp(s, "raiz") == 0;
}

// --------------------- POSFIXA -> INFIXA ---------------------
char *getFormaInFixa(char *Str) {
    PilhaStr p;
    p.topo = -1;

    char copia[512];
    strcpy(copia, Str);

    char *token = strtok(copia, " ");

    while (token != NULL) {

        if (ehOperador(token)) {
            // operador binário
            char b[512], a[512], nova[512];
            strcpy(b, popStr(&p));
            strcpy(a, popStr(&p));

            sprintf(nova, "(%s%s%s)", a, token, b);
            pushStr(&p, nova);
        }
        else if (ehFuncao(token)) {
            // operador unário
            char a[512], nova[512];
            strcpy(a, popStr(&p));

            if (strcmp(token, "raiz") == 0)
                sprintf(nova, "sqrt(%s)", a);
            else
                sprintf(nova, "%s(%s)", token, a);

            pushStr(&p, nova);
        }
        else {
            // número
            pushStr(&p, token);
        }

        token = strtok(NULL, " ");
    }

    char *resultado = malloc(512);
    strcpy(resultado, popStr(&p));
    return resultado;
}

// ------------------- AVALIA POSFIXA --------------------
float getValorPosFixa(char *StrPosFixa) {
    PilhaNum p;
    p.topo = -1;

    char copia[512];
    strcpy(copia, StrPosFixa);

    char *token = strtok(copia, " ");

while (token != NULL) {

    if (ehOperador(token)) {
        float b = popNum(&p);
        float a = popNum(&p);

        if (strcmp(token, "+") == 0) pushNum(&p, a + b);
        else if (strcmp(token, "-") == 0) pushNum(&p, a - b);
        else if (strcmp(token, "*") == 0) pushNum(&p, a * b);
        else if (strcmp(token, "/") == 0) pushNum(&p, a / b);
        else if (strcmp(token, "%") == 0) pushNum(&p, fmod((double)a, (double)b));
        else if (strcmp(token, "^") == 0) pushNum(&p, pow((double)a, (double)b));
    }
    else if (ehFuncao(token)) {
        float a = popNum(&p);

        if (strcmp(token, "sen") == 0) pushNum(&p, (float) sin((double)a * M_PI / 180.0));
        else if (strcmp(token, "cos") == 0) pushNum(&p, (float) cos((double)a * M_PI / 180.0));
        else if (strcmp(token, "tg") == 0)  pushNum(&p, (float) tan((double)a * M_PI / 180.0));
        else if (strcmp(token, "log") == 0) pushNum(&p, (float) log10((double)a));
        else if (strcmp(token, "raiz") == 0) pushNum(&p, (float) sqrt((double)a));
    }
    else {
        pushNum(&p, atof(token));
    }

    token = strtok(NULL, " ");
}

    return popNum(&p);
}

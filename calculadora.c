#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "calculadora.h"

#ifndef NAN
#define NAN (0.0f/0.0f) // NAN not a number (ja definido dentro de math.h mas para evitar erro de compilação em diferentes ambientes)
#endif

#ifndef PI
#define PI 3.141592 // define PI (completo) para evitar imprecisão nos calculos
#endif

// Nó da pilha para números (float)
typedef struct NodeNum {
    float data;
    struct NodeNum *prox;
} NodeNum;

typedef struct {
    NodeNum *top; // topo da struct
} PilhaNum;

typedef struct NodeStr {
    char *data;
    int prec; // prioridade da operação matematica
    struct NodeStr *prox;
} NodeStr;

typedef struct {
    NodeStr *top; // topo da struct (tipo string)
} PilhaStr;

void initPilhaNum(PilhaNum *pilha) {
    if (pilha) pilha->top = NULL; // se o ponteiro for valido inicializa a pilha com null
}

void adicionarValor(PilhaNum *pilha, float valor) {
    if (!pilha) return;
    NodeNum *newNode = (NodeNum *) malloc(sizeof(NodeNum));
    if (newNode) {
        newNode->data = valor;
        newNode->prox = pilha->top; 
        pilha->top = newNode;
    }
}

float removerValor(PilhaNum *pilha) {
    if (!pilha || pilha->top == NULL) return 0.0; // se nao ha nada para remover, retorna 0
    NodeNum *temp = pilha->top;
    float valor = temp->data;
    pilha->top = temp->prox; // desempilha / remove o valor
    free(temp);
    return valor;
}

void initPilhaStr(PilhaStr *pilha) { // inicializa pilha (formato String)
    if (pilha) pilha->top = NULL;
}

void pushStr(PilhaStr *pilha, char *str, int prec) { // função push para concatenar 
    if (!pilha || !str) return;
    NodeStr *newNode = (NodeStr *)malloc(sizeof(NodeStr));
    if (newNode) {
        newNode->data = strdup(str);
        newNode->prec = prec;
        newNode->prox = pilha->top;
        pilha->top = newNode;
    }
}

char *removerTopo(PilhaStr *pilha, int *precOut) {
    if (!pilha || pilha->top == NULL) return NULL;
    
    NodeStr *temp = pilha->top;
    char *strRemovida = temp->data;
    
    if (precOut) *precOut = temp->prec;
    
    pilha->top = temp->prox;
    free(temp);
    
    return strRemovida; // retorna a string removida do topo da pilha
}

// hierarquia de operadores
// 4: numeros e funçoes
// 3: potencia
// 2: multiplicação e divisao (*, /, %)
// 1: soma e sub (+, -)
int getPrecedence(char *token) {
    if (strcmp(token, "^") == 0) return 3;
    if (strcmp(token, "*") == 0 || strcmp(token, "/") == 0 || strcmp(token, "%") == 0) return 2;
    if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0) return 1;
    return 0; // desconhecido
}

int is_number_token(char *token) { // o numero é token? ...
    if (!token || *token == '\0') return 0;

    int i = 0;
    int pontos = 0;
    if (token[0] == '-') { // se numero começar com -
        if (token[1] == '\0') return 0; // e o numero seguinte for nulo (\0), não é um numero e apenas o operador '-'
        i = 1; 
    }
    for (; token[i] != '\0'; i++) {
        if (token[i] == '.') {
            pontos++;
            if (pontos > 1) return 0;  // se tiver mais que um . no numero é invalido
        }
        else if (token[i] < '0' || token[i] > '9') return 0;
    }
    return 1;
}

int is_operator(char *token) { // compara se o token é operador
    if (strcmp(token, "+") == 0) return 1;
    if (strcmp(token, "-") == 0) return 1;
    if (strcmp(token, "*") == 0) return 1;
    if (strcmp(token, "/") == 0) return 1;
    if (strcmp(token, "^") == 0) return 1;
    if (strcmp(token, "%") == 0) return 1;
    return 0;
}

int is_function(char *token) { // compara se o token é função
    if (strcmp(token, "raiz") == 0) return 1;
    if (strcmp(token, "sen") == 0) return 1;
    if (strcmp(token, "cos") == 0) return 1;
    if (strcmp(token, "tg") == 0) return 1;
    if (strcmp(token, "log") == 0) return 1;
    return 0;
}


float getValorPosFixa(char *StrPosFixa) {
    PilhaNum pilha; 
    initPilhaNum(&pilha); 

    char *copia = strdup(StrPosFixa);
    char *token = strtok(copia, " ");

    while (token != NULL) {
        if (is_number_token(token)) {
            adicionarValor(&pilha, atof(token)); // se o token for um número ele é convertido de string para float (atof)
        } 
        else if (is_operator(token)) {
            if (pilha.top == NULL || pilha.top->prox == NULL) {
                free(copia); return NAN;
            }

            float b = removerValor(&pilha);
            float a = removerValor(&pilha);
            float res = 0;
            
            if (isnan(a) || isnan(b)) res = NAN;
            else if (token[0] == '+') res = a + b;
            else if (token[0] == '-') res = a - b;
            else if (token[0] == '*') res = a * b;
            else if (token[0] == '/') res = (b == 0) ? NAN : a / b;
            else if (token[0] == '^') res = pow(a, b);
            else if (token[0] == '%') res = (b == 0) ? NAN : fmod(a, b);
            
            adicionarValor(&pilha, res);
        } 
        else if (is_function(token)) {
            if (pilha.top == NULL) { free(copia); return NAN; }

            float a = removerValor(&pilha);
            float res = 0;
            
            if (isnan(a)) res = NAN;
            else {
                float rad = a * (PI / 180.0);
                if (strcmp(token, "raiz") == 0) res = (a < 0) ? NAN : sqrt(a);
                else if (strcmp(token, "sen") == 0) res = sin(rad);
                else if (strcmp(token, "cos") == 0) res = cos(rad);
                else if (strcmp(token, "tg") == 0)  res = tan(rad);
                else if (strcmp(token, "log") == 0) res = (a <= 0) ? NAN : log10(a);
            }
            adicionarValor(&pilha, res);
        }
        token = strtok(NULL, " ");
    }

    float resultado = removerValor(&pilha);
    if (pilha.top != NULL) {
        resultado = NAN; 
        while(pilha.top != NULL) removerValor(&pilha); 
    }

    free(copia);
    return resultado;
}

char *getFormaInFixa(char *posFixaStr) {
    if (!posFixaStr) return NULL;

    PilhaStr pilha;
    initPilhaStr(&pilha);

    char *copia = strdup(posFixaStr);
    char *token = strtok(copia, " ");
    
    while (token != NULL) {
        if (is_number_token(token)) {
            // Numeros tem prioridade MAX (4), nunca precisam de parenteses
            pushStr(&pilha, token, 4);
        } 
        else if (is_operator(token)) {
            int p2, p1;
            char *op2 = removerTopo(&pilha, &p2);
            char *op1 = removerTopo(&pilha, &p1);

            if (!op1 || !op2) {
                if(op1) free(op1); if(op2) free(op2);
                while(pilha.top != NULL) free(removerTopo(&pilha, NULL));
                free(copia); return NULL; 
            }
            
            int currentPrec = getPrecedence(token);
            // se o operando interno tiver precedencia MENOR que o atual, precisa de parenteses.
            
            char *fmt1 = "%s";
            char *fmt2 = "%s";
            
            // Checa esquerda
            if (p1 < currentPrec) fmt1 = "(%s)";
            
            if (p2 < currentPrec || (p2 == currentPrec && (token[0] == '-' || token[0] == '/' || token[0] == '^'))) {
                fmt2 = "(%s)";
            }
            
            int len = strlen(op1) + strlen(token) + strlen(op2) + 10; // calculo para alocar memoria necessaria
            char *buffer = (char *) malloc(len * sizeof(char));
            
            if (buffer) {
                // Monta string temporaria com formatação correta
                char tempBuffer[1024]; // Buffer local para montagem dos pedacos
                sprintf(tempBuffer, "%s%s%s", fmt1, token, fmt2);
                
                // Preenche o buffer final
                sprintf(buffer, tempBuffer, op1, op2);
                
                pushStr(&pilha, buffer, currentPrec);
                free(buffer);
            }

            free(op1);
            free(op2);
        } 
        else if (is_function(token)) {
            int p1;
            char *op1 = removerTopo(&pilha, &p1);
            if (!op1) {
                while(pilha.top != NULL) free(removerTopo(&pilha, NULL));
                free(copia); return NULL;
            }

            int len = strlen(token) + strlen(op1) + 4; // calculo para alocar memoria necessaria
            char *buffer = (char *) malloc(len * sizeof(char));
            
            if (buffer) {
                sprintf(buffer, "%s(%s)", token, op1);
                pushStr(&pilha, buffer, 4); 
                free(buffer);
            }
            
            free(op1);
        }
        token = strtok(NULL, " ");
    }

    // Retorno final
    int finalP;
    char *resultado = removerTopo(&pilha, &finalP);
    
    if (pilha.top != NULL) {
        while(pilha.top != NULL) { char *t = removerTopo(&pilha, NULL); free(t); }
        if(resultado) free(resultado);
        free(copia);
        return NULL; 
    }

    free(copia);
    return resultado; 
}
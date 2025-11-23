#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculadora.h"

void executarTeste(int id, char *posFixa, char *infixaEsperada, char *valorEsperado) { // ID do teste, pox-fixa, infixa esperada e o valor esperado (formatado em char)
    Expressao expressao;
    
    // Limpa memoria para garantir consistencia
    memset(expressao.posFixa, 0, 512);
    memset(expressao.inFixa, 0, 512);
    
    strcpy(expressao.posFixa, posFixa);

    // Executa o calculo
    expressao.Valor = getValorPosFixa(expressao.posFixa);
    
    // Testa conversão
    char *resultadoInFixa = getFormaInFixa(expressao.posFixa);
    if (resultadoInFixa) { // se não houver erros com o resultado ...
        strcpy(expressao.inFixa, resultadoInFixa); // atribui ele para expressao.inFixa
        free(resultadoInFixa);
    } else {
        strcpy(expressao.inFixa, "ERRO");
    }

    printf("=-=-=-=-=-=-=-=-=-\n\n");
    printf("* Teste #%d \t %s\n", id, expressao.posFixa); // ID do teste junto da expressao pos-fixa
    printf("Infixa Esperada:  %s\n", infixaEsperada);
    printf("Infixa Gerada:    %s\n", expressao.inFixa);
    printf("Valor Esperado:   %s\n", valorEsperado);
    printf("Valor Calculado:  %.4f\n\n", expressao.Valor);
}

int main() {
    printf("\nCALCULADORA HP12C - (Avaliador de Expressoes Numericas)\n\n");

    // Testes
    executarTeste(1, "3 4 + 5 *", "(3+4)*5", "35");
    executarTeste(2, "7 2 * 4 +", "7*2+4", "18");
    executarTeste(3, "8 5 2 4 + * +", "8+5*(2+4)", "38");
    executarTeste(4, "6 2 / 3 + 4 *", "(6/2+3)*4", "24");
    executarTeste(5, "9 5 4 8 2 * + * +", "9+5*(4+8*2)", "109");
    executarTeste(6, "2 3 + log 5 /", "log(2+3)/5", "Aprox. 0.14");
    executarTeste(7, "10 log 3 ^ 2 +", "log(10)^3+2", "3");
    executarTeste(8, "45 60 + 30 cos *", "(45+60)*cos(30)", "Aprox. 90.93");
    executarTeste(9, "45 sen 2 ^ 0.5 +", "sen(45)^2+0,5", "1");
    executarTeste(10, "-10 raiz", "raiz(-10)", "NAN");
    executarTeste(11, "2.5 4 * 100 raiz +", "2.5*4+raiz(100)", "20");
    executarTeste(12, "5 +", "ERRO", "NAN"); // teste para erro (necessário mais de um operando)
    executarTeste(13, "5 5", "ERRO", "NAN"); // teste para erro (necessário operador)

    return 0;
}
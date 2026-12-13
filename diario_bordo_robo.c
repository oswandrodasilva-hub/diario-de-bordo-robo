/*
 * Diario de Bordo do Robo - Projeto-Prova de Manipulacao de Arquivos
 * Engenharia da Computacao (Algoritmo e Pensamento Computacional)
 *
 * O que este programa faz:
 *  - Registra os testes de bancada do gerador (Testes A, B, C e D)
 *    num arquivo CSV, SEM apagar os registros antigos (modo "a").
 *  - Le o arquivo de volta (modo "r") e mostra a tabela com a
 *    potencia de cada teste (P = V x I), a media e a maior potencia.
 *
 * E o mesmo conceito do "diario de bordo do robo" do plano Dexter:
 * o robo (e o gerador) gravam o que aconteceu num arquivo, e o
 * programa le depois para analisar. Array guarda enquanto o
 * programa esta aberto; arquivo guarda depois que ele fecha.
 *
 * Compilar:  gcc -Wall -o diario_bordo_robo diario_bordo_robo.c
 * Executar:  ./diario_bordo_robo
 */

#include <stdio.h>
#include <string.h>

#define MAX_TESTES 50
#define ARQUIVO "testes_gerador.csv"

/* ---------- Registrar um teste novo (acrescenta no fim do arquivo) ---------- */
void registrar_teste(void) {
    char tipo;
    float tensao, corrente, potencia;

    printf("\nTipo do teste (A, B, C ou D): ");
    scanf(" %c", &tipo);
    printf("Tensao medida (V): ");
    scanf("%f", &tensao);
    printf("Corrente medida (A): ");
    scanf("%f", &corrente);

    potencia = tensao * corrente; /* P = V x I (lei de Ohm / potencia) */

    /* Modo "a" = append: escreve no FINAL, sem apagar o que ja tinha.
       Se usasse "w", apagaria todos os testes anteriores! */
    FILE *arquivo = fopen(ARQUIVO, "a");
    if (arquivo == NULL) {
        printf("Erro: nao consegui abrir o arquivo %s\n", ARQUIVO);
        return;
    }

    fprintf(arquivo, "%c;%.2f;%.2f;%.2f\n", tipo, tensao, corrente, potencia);
    fclose(arquivo); /* fechar garante que gravou de verdade */

    printf("Teste %c registrado: %.2f V x %.2f A = %.2f W\n",
           tipo, tensao, corrente, potencia);
}

/* ---------- Listar os testes gravados e calcular estatisticas ---------- */
void listar_testes(void) {
    /* Arrays paralelos: guardam os dados lidos do arquivo */
    char tipos[MAX_TESTES];
    float tensoes[MAX_TESTES];
    float correntes[MAX_TESTES];
    float potencias[MAX_TESTES];
    int n = 0;

    FILE *arquivo = fopen(ARQUIVO, "r");
    if (arquivo == NULL) {
        printf("\nNenhum teste registrado ainda. Registre o primeiro!\n");
        return;
    }

    char linha[100];
    /* fgets le linha por linha; retorna NULL quando o arquivo acaba (EOF) */
    while (fgets(linha, 100, arquivo) != NULL && n < MAX_TESTES) {
        /* sscanf quebra a linha "C;12.50;0.80;10.00" nos 4 valores */
        if (sscanf(linha, " %c;%f;%f;%f",
                   &tipos[n], &tensoes[n], &correntes[n], &potencias[n]) == 4) {
            n++;
        }
    }
    fclose(arquivo);

    if (n == 0) {
        printf("\nArquivo existe, mas esta vazio.\n");
        return;
    }

    printf("\n--- Testes registrados (%d) ---\n", n);
    printf("Tipo | Tensao (V) | Corrente (A) | Potencia (W)\n");
    float soma = 0;
    float maior = potencias[0];
    for (int i = 0; i < n; i++) {
        printf("  %c  |   %6.2f   |    %6.2f    |   %6.2f\n",
               tipos[i], tensoes[i], correntes[i], potencias[i]);
        soma = soma + potencias[i];
        if (potencias[i] > maior) {
            maior = potencias[i];
        }
    }
    printf("Potencia media: %.2f W\n", soma / n);
    printf("Maior potencia: %.2f W\n", maior);
}

/* ---------- Menu principal ---------- */
int main(void) {
    int opcao;

    printf("=== Diario de Bordo - Testes do Gerador ===\n");
    do {
        printf("\n1 - Registrar teste\n");
        printf("2 - Listar testes e estatisticas\n");
        printf("3 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            registrar_teste();
        } else if (opcao == 2) {
            listar_testes();
        } else if (opcao != 3) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 3);

    printf("Ate logo, Oswandro. Os testes ficam salvos em %s\n", ARQUIVO);
    return 0;
}

/*
 * Analise da producao de pocos petroliferos
 * Calculo da soma, media, maximo e minimo (e indicadores complementares)
 *
 * ISPTEC - Computacao Cientifica - Grupo 3
 *
 * Compilar:  gcc -std=c99 -Wall -Wextra -pedantic -o producao_pocos producao_pocos.c -lm
 * Executar:  ./producao_pocos
 *
 * Todas as producoes sao taxas diarias em barris por dia (bbl/d),
 * referentes ao mesmo periodo de medicao.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POCOS 1000

/* Descarta o resto da linha de entrada (evita ciclos infinitos com texto invalido). */
static void limpar_linha(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descartar */
    }
}

/* Le o numero de pocos; repete o pedido ate receber um valor valido. */
static int ler_numero_pocos(void) {
    int n;
    for (;;) {
        printf("Numero de pocos (1 a %d): ", MAX_POCOS);
        int r = scanf("%d", &n);
        if (r == EOF) {
            printf("\nErro: entrada terminada antes de receber o numero de pocos.\n");
            exit(1);
        }
        limpar_linha();
        if (r == 1 && n >= 1 && n <= MAX_POCOS) {
            return n;
        }
        printf("Erro: introduza um numero inteiro entre 1 e %d.\n", MAX_POCOS);
    }
}

/* Le a producao de um poco (bbl/d); aceita zero, rejeita valores negativos ou texto. */
static double ler_producao(int poco) {
    double p;
    for (;;) {
        printf("Producao do poco %d (bbl/d): ", poco);
        int r = scanf("%lf", &p);
        if (r == EOF) {
            printf("\nErro: entrada terminada antes de receber todas as producoes.\n");
            exit(1);
        }
        limpar_linha();
        if (r == 1 && p >= 0.0 && isfinite(p)) {
            return p;
        }
        printf("Erro: introduza uma producao valida (numero nao negativo).\n");
    }
}

static int comparar_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

/* Mediana: copia o vetor, ordena e devolve o valor central. */
static double mediana(const double v[], int n) {
    double copia[MAX_POCOS];
    for (int i = 0; i < n; i++) copia[i] = v[i];
    qsort(copia, (size_t)n, sizeof copia[0], comparar_double);
    return (n % 2 == 1) ? copia[n / 2] : (copia[n / 2 - 1] + copia[n / 2]) / 2.0;
}

int main(void) {
    double producao[MAX_POCOS];
    int n = ler_numero_pocos();

    for (int i = 0; i < n; i++) {
        producao[i] = ler_producao(i + 1);
    }

    /* Uma unica passagem: soma, maximo e minimo (em caso de empate fica o primeiro poco). */
    double soma = 0.0, maximo = producao[0], minimo = producao[0];
    int indice_max = 0, indice_min = 0;
    for (int i = 0; i < n; i++) {
        soma += producao[i];
        if (producao[i] > maximo) { maximo = producao[i]; indice_max = i; }
        if (producao[i] < minimo) { minimo = producao[i]; indice_min = i; }
    }
    double media = soma / n;

    /* Desvio padrao populacional (os n pocos constituem todo o conjunto analisado). */
    double soma_quadrados = 0.0;
    for (int i = 0; i < n; i++) {
        double d = producao[i] - media;
        soma_quadrados += d * d;
    }
    double desvio_padrao = sqrt(soma_quadrados / n);

    printf("\n--- RESULTADOS DA ANALISE ---\n");
    printf("Producao total:   %.2f bbl/d\n", soma);
    printf("Producao media:   %.2f bbl/d\n", media);
    printf("Producao maxima:  %.2f bbl/d (Poco %d)\n", maximo, indice_max + 1);
    printf("Producao minima:  %.2f bbl/d (Poco %d)\n", minimo, indice_min + 1);
    printf("Amplitude:        %.2f bbl/d\n", maximo - minimo);
    if (minimo > 0.0) {
        printf("Razao max/min:    %.2f\n", maximo / minimo);
    } else {
        printf("Razao max/min:    indefinida (minimo igual a zero)\n");
    }
    printf("Mediana:          %.2f bbl/d\n", mediana(producao, n));
    printf("Desvio padrao:    %.2f bbl/d\n", desvio_padrao);

    printf("\n--- COMPARACAO DE CADA POCO COM A MEDIA ---\n");
    printf("%-6s %12s %12s %10s %9s  %s\n", "Poco", "Producao", "Desvio", "Desvio %", "Quota %", "Situacao");
    for (int i = 0; i < n; i++) {
        double desvio = producao[i] - media;
        double desvio_pct = (media > 0.0) ? desvio / media * 100.0 : 0.0;
        double quota = (soma > 0.0) ? producao[i] / soma * 100.0 : 0.0;
        const char *situacao = (desvio > 0.0) ? "acima da media"
                             : (desvio < 0.0) ? "abaixo da media" : "igual a media";
        printf("%-6d %12.2f %+12.2f %+10.1f %9.1f  %s\n",
               i + 1, producao[i], desvio, desvio_pct, quota, situacao);
    }

    return 0;
}

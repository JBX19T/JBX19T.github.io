#include <stdio.h>

int main(void) {
    int n, i;
    int indiceMax = 1, indiceMin = 1;
    double producao, soma = 0.0;
    double maximo, minimo, media;

    printf("Numero de pocos: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Erro: introduza um numero de pocos maior que zero.\n");
        return 1;
    }

    for (i = 1; i <= n; i++) {
        printf("Producao do poco %d (bbl/d): ", i);
        if (scanf("%lf", &producao) != 1 || producao < 0) {
            printf("Erro: introduza uma producao valida (nao negativa).\n");
            return 1;
        }

        soma += producao;

        if (i == 1) {
            maximo = producao;
            minimo = producao;
        } else {
            if (producao > maximo) {
                maximo = producao;
                indiceMax = i;
            }
            if (producao < minimo) {
                minimo = producao;
                indiceMin = i;
            }
        }
    }

    media = soma / n;

    printf("\n--- RESULTADOS DA ANALISE ---\n");
    printf("Producao total: %.2f bbl/d\n", soma);
    printf("Producao media: %.2f bbl/d\n", media);
    printf("Producao maxima: %.2f bbl/d (Poco %d)\n",
           maximo, indiceMax);
    printf("Producao minima: %.2f bbl/d (Poco %d)\n",
           minimo, indiceMin);

    return 0;
}

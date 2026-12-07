/*
 * Lucas reis de oliveira - 202111140034
 * atividade 02 - estrutura de dados
 *
 * Compilar: gcc -std=c11 -O0 -Wall main.c ordenacao.c -o ordenacao
 */
#include <stdio.h>
#include <stdlib.h>
#include "ordenacao.h"

static int ler_opcao(const char *msg, int min, int max) {
    int op;
    do {
        printf("%s", msg);
        if (scanf("%d", &op) != 1) { while (getchar() != '\n'); op = min - 1; }
    } while (op < min || op > max);
    return op;
}

int main(void) {
    const int tamanhos[] = {10, 100, 1000, 10000};

    int t = ler_opcao("Quantidade de valores:\n 1) 10\n 2) 100\n 3) 1.000\n 4) 10.000\nOpcao: ", 1, 4);
    int n = tamanhos[t - 1];

    int modo = ler_opcao("\nDisposicao inicial:\n 1) Descendente\n 2) Aleatoria\nOpcao: ", 1, 2);

    int *v = malloc(n * sizeof(int));
    if (!v) { fprintf(stderr, "Sem memoria\n"); return 1; }
    gerar_vetor(v, n, modo);

    if (ler_opcao("\nMostrar vetor de entrada?\n 1) Sim\n 2) Nao\nOpcao: ", 1, 2) == 1) {
        printf("\nVetor de entrada:\n");
        imprimir_vetor(v, n);
    }

    int grupo = ler_opcao("\nGrupo de algoritmos:\n 1) Bubble / Selection / Insertion\n"
                          " 2) Merge / Quick / Heap\n 3) Radix / Bucket / Counting\nOpcao: ", 1, 3);
    int alg = (grupo - 1) * 3 + ler_opcao("\nAlgoritmo (1, 2 ou 3, na ordem do grupo): ", 1, 3);

    Metricas m;
    ordenar(v, n, alg, &m);

    printf("\n=== Resultado (%s) ===\n", nome_algoritmo(alg));
    printf("Vetor ordenado:\n");
    imprimir_vetor(v, n);
    printf("\nTempo de execucao: %.6f ms\n", m.tempo_ms);
    printf("Comparacoes: %lld\n", m.comparacoes);
    printf("Trocas: %lld\n", m.trocas);

    free(v);
    return 0;
}

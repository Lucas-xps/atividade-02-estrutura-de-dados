/*
 *  Lucas reis de oliveira - 202111140034
 * atividade 02 - estrutura de dados
 *
 * Convenções de contagem:
 *  - comparacoes: cada comparação entre elementos do vetor.
 *  - trocas: cada troca (swap) ou movimentação/cópia de elemento
 *    (nos algoritmos que não usam swap, como Merge, Insertion,
 *    Counting, Radix e Bucket, conta-se cada escrita de elemento).
 *  - tempo: apenas o tempo da ordenação, medido com timespec_get.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordenacao.h"

/* ---------- utilitários ---------- */

static void troca(int *a, int *b, Metricas *m) {
    int t = *a; *a = *b; *b = t;
    m->trocas++;
}

static double agora_ms(void) {
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

/* ---------- grupo 1: simples ---------- */

static void bubblesort(int *v, int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;
        for (int j = 0; j < n - i - 1; j++) {
            m->comparacoes++;
            if (v[j] > v[j + 1]) { troca(&v[j], &v[j + 1], m); trocou = 1; }
        }
        if (!trocou) break;
    }
}

static void selectionsort(int *v, int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (v[j] < v[min]) min = j;
        }
        if (min != i) troca(&v[i], &v[min], m);
    }
}

static void insertionsort(int *v, int n, Metricas *m) {
    for (int i = 1; i < n; i++) {
        int chave = v[i], j = i - 1;
        while (j >= 0) {
            m->comparacoes++;
            if (v[j] > chave) { v[j + 1] = v[j]; m->trocas++; j--; }
            else break;
        }
        if (j + 1 != i) { v[j + 1] = chave; m->trocas++; }
    }
}

/* ---------- grupo 2: eficientes ---------- */

static void merge(int *v, int *aux, int ini, int meio, int fim, Metricas *m) {
    int i = ini, j = meio + 1, k = ini;
    while (i <= meio && j <= fim) {
        m->comparacoes++;
        if (v[i] <= v[j]) aux[k++] = v[i++];
        else              aux[k++] = v[j++];
    }
    while (i <= meio) aux[k++] = v[i++];
    while (j <= fim)  aux[k++] = v[j++];
    for (k = ini; k <= fim; k++) { v[k] = aux[k]; m->trocas++; }
}

static void merge_rec(int *v, int *aux, int ini, int fim, Metricas *m) {
    if (ini >= fim) return;
    int meio = (ini + fim) / 2;
    merge_rec(v, aux, ini, meio, m);
    merge_rec(v, aux, meio + 1, fim, m);
    merge(v, aux, ini, meio, fim, m);
}

static void mergesort_(int *v, int n, Metricas *m) {
    int *aux = malloc(n * sizeof(int));
    if (!aux) { fprintf(stderr, "Sem memoria\n"); exit(1); }
    merge_rec(v, aux, 0, n - 1, m);
    free(aux);
}

static int particiona(int *v, int lo, int hi, Metricas *m) {
    int pivo = v[hi], i = lo - 1;
    for (int j = lo; j < hi; j++) {
        m->comparacoes++;
        if (v[j] <= pivo) {
            i++;
            if (i != j) troca(&v[i], &v[j], m);
        }
    }
    if (i + 1 != hi) troca(&v[i + 1], &v[hi], m);
    return i + 1;
}

static void quick_rec(int *v, int lo, int hi, Metricas *m) {
    if (lo >= hi) return;
    int p = particiona(v, lo, hi, m);
    quick_rec(v, lo, p - 1, m);
    quick_rec(v, p + 1, hi, m);
}

static void quicksort(int *v, int n, Metricas *m) {
    quick_rec(v, 0, n - 1, m);
}

static void peneira(int *v, int n, int i, Metricas *m) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, maior = i;
        if (l < n) { m->comparacoes++; if (v[l] > v[maior]) maior = l; }
        if (r < n) { m->comparacoes++; if (v[r] > v[maior]) maior = r; }
        if (maior == i) break;
        troca(&v[i], &v[maior], m);
        i = maior;
    }
}

static void heapsort(int *v, int n, Metricas *m) {
    for (int i = n / 2 - 1; i >= 0; i--) peneira(v, n, i, m);
    for (int i = n - 1; i > 0; i--) {
        troca(&v[0], &v[i], m);
        peneira(v, i, 0, m);
    }
}

/* ---------- grupo 3: não comparativos ---------- */

static void minmax(const int *v, int n, int *min, int *max, Metricas *m) {
    *min = *max = v[0];
    for (int i = 1; i < n; i++) {
        m->comparacoes++; if (v[i] < *min) *min = v[i];
        m->comparacoes++; if (v[i] > *max) *max = v[i];
    }
}

static void countingsort(int *v, int n, Metricas *m) {
    int min, max;
    minmax(v, n, &min, &max, m);
    int k = max - min + 1;
    int *cont = calloc(k, sizeof(int));
    int *saida = malloc(n * sizeof(int));
    if (!cont || !saida) { fprintf(stderr, "Sem memoria\n"); exit(1); }
    for (int i = 0; i < n; i++) cont[v[i] - min]++;
    for (int i = 1; i < k; i++) cont[i] += cont[i - 1];
    for (int i = n - 1; i >= 0; i--) { saida[--cont[v[i] - min]] = v[i]; m->trocas++; }
    for (int i = 0; i < n; i++) { v[i] = saida[i]; m->trocas++; }
    free(cont); free(saida);
}

static void radixsort(int *v, int n, Metricas *m) {
    int min, max;
    minmax(v, n, &min, &max, m);
    int *saida = malloc(n * sizeof(int));
    if (!saida) { fprintf(stderr, "Sem memoria\n"); exit(1); }
    /* trabalha com (v - min) para suportar negativos */
    for (long long exp = 1; (long long)(max - min) / exp > 0; exp *= 10) {
        int cont[10] = {0};
        for (int i = 0; i < n; i++) cont[((v[i] - min) / exp) % 10]++;
        for (int d = 1; d < 10; d++) cont[d] += cont[d - 1];
        for (int i = n - 1; i >= 0; i--) {
            saida[--cont[((v[i] - min) / exp) % 10]] = v[i];
            m->trocas++;
        }
        for (int i = 0; i < n; i++) { v[i] = saida[i]; m->trocas++; }
    }
    free(saida);
}

static void bucketsort(int *v, int n, Metricas *m) {
    int min, max;
    minmax(v, n, &min, &max, m);
    int nb = n;                                  /* um balde por elemento */
    long long faixa = (long long)max - min + 1;
    int *cont = calloc(nb + 1, sizeof(int));
    int *idx = malloc(n * sizeof(int));
    int *tmp = malloc(n * sizeof(int));
    if (!cont || !idx || !tmp) { fprintf(stderr, "Sem memoria\n"); exit(1); }

    for (int i = 0; i < n; i++) {
        idx[i] = (int)(((long long)(v[i] - min) * nb) / faixa);
        cont[idx[i] + 1]++;
    }
    for (int b = 0; b < nb; b++) cont[b + 1] += cont[b];   /* início de cada balde */

    int *pos = malloc(nb * sizeof(int));
    for (int b = 0; b < nb; b++) pos[b] = cont[b];
    for (int i = 0; i < n; i++) { tmp[pos[idx[i]]++] = v[i]; m->trocas++; }

    /* insertion sort dentro de cada balde */
    for (int b = 0; b < nb; b++) {
        int ini = cont[b], fim = cont[b + 1];
        for (int i = ini + 1; i < fim; i++) {
            int chave = tmp[i], j = i - 1;
            while (j >= ini) {
                m->comparacoes++;
                if (tmp[j] > chave) { tmp[j + 1] = tmp[j]; m->trocas++; j--; }
                else break;
            }
            if (j + 1 != i) { tmp[j + 1] = chave; m->trocas++; }
        }
    }
    for (int i = 0; i < n; i++) { v[i] = tmp[i]; m->trocas++; }
    free(cont); free(idx); free(tmp); free(pos);
}

/* ---------- interface do TAD ---------- */

const char *nome_algoritmo(int a) {
    static const char *nomes[] = {"?", "Bubblesort", "Selectionsort", "Insertionsort",
        "Mergesort", "Quicksort", "Heapsort", "Radixsort", "Bucketsort", "Countingsort"};
    return (a >= 1 && a <= 9) ? nomes[a] : nomes[0];
}

void ordenar(int *v, int n, int algoritmo, Metricas *m) {
    m->comparacoes = 0; m->trocas = 0; m->tempo_ms = 0;
    if (n <= 1) return;
    double t0 = agora_ms();
    switch (algoritmo) {
        case BUBBLE:    bubblesort(v, n, m);    break;
        case SELECTION: selectionsort(v, n, m); break;
        case INSERTION: insertionsort(v, n, m); break;
        case MERGE:     mergesort_(v, n, m);    break;
        case QUICK:     quicksort(v, n, m);     break;
        case HEAP:      heapsort(v, n, m);      break;
        case RADIX:     radixsort(v, n, m);     break;
        case BUCKET:    bucketsort(v, n, m);    break;
        case COUNTING:  countingsort(v, n, m);  break;
    }
    m->tempo_ms = agora_ms() - t0;
}

void gerar_vetor(int *v, int n, int modo) {
    if (modo == 1) {                       /* descendente */
        for (int i = 0; i < n; i++) v[i] = n - i;
    } else {                               /* aleatório */
        srand((unsigned)time(NULL));
        for (int i = 0; i < n; i++) v[i] = rand() % 10000;
    }
}

void imprimir_vetor(const int *v, int n) {
    for (int i = 0; i < n; i++) printf("%d ", v[i]);
    printf("\n");
}

/*
 * Lucas reis de oliveira - 202111140034
 * atividade 02 - estrutura de dados
 */
#ifndef ORDENACAO_H
#define ORDENACAO_H

/* Métricas coletadas durante a ordenação */
typedef struct {
    long long comparacoes;
    long long trocas;      /* trocas (swaps) ou movimentações de elementos */
    double    tempo_ms;    /* tempo de execução em milissegundos */
} Metricas;

/* Identificadores dos algoritmos */
enum {
    BUBBLE = 1, SELECTION, INSERTION,
    MERGE, QUICK, HEAP,
    RADIX, BUCKET, COUNTING
};

/* Retorna o nome do algoritmo */
const char *nome_algoritmo(int algoritmo);

/* Ordena v[0..n-1] com o algoritmo escolhido, preenchendo as métricas */
void ordenar(int *v, int n, int algoritmo, Metricas *m);

/* Preenche v: modo 1 = descendente, modo 2 = aleatório */
void gerar_vetor(int *v, int n, int modo);

/* Imprime o vetor */
void imprimir_vetor(const int *v, int n);

#endif

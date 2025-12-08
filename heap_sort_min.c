#include <stdlib.h>
#include "heap_sort_min.h"

static void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

/* Ajusta o min-heap a partir de i */
static void min_heapify(int *A, int n, int i) {
    while (1) {
        int menor = i;
        int l = 2*i + 1;
        int r = 2*i + 2;

        if (l < n && A[l] < A[menor])
            menor = l;
        if (r < n && A[r] < A[menor])
            menor = r;

        if (menor == i) break;

        swap(&A[i], &A[menor]);
        i = menor;
    }
}

/* Constrói um Min-Heap */
static void build_min_heap(int *A, int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        min_heapify(A, n, i);
}

/* Remove o menor elemento do heap */
static int heap_extract_min(int *A, int *n) {
    int min = A[0];
    A[0] = A[*n - 1];
    (*n)--;
    min_heapify(A, *n, 0);
    return min;
}

/* HEAPSORT min-heap */
void heapsort_min(int *A, int n) {
    int tamanho = n;
    int *temp = malloc(sizeof(int) * n);

    build_min_heap(A, n);

    for (int i = 0; i < n; i++)
        temp[i] = heap_extract_min(A, &tamanho);

    for (int i = 0; i < n; i++)
        A[i] = temp[i];

    free(temp);
}

/* Wrapper compatível com o seu projeto */
void heapsort_min_wrapper(int *A, int n) {
    heapsort_min(A, n);
}

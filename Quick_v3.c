#include "quick_sort.h"
#include <stdlib.h>

static void troca(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static int particiona3(int v[], int low, int high) {
    // pivô aleatório
    int random_index = low + rand() % (high - low + 1);
    troca(&v[random_index], &v[low]);

    int pivot = v[low];

    int i = low - 1;
    int j = high + 1;

    while (1) {
        do { i++; } while (v[i] < pivot);
        do { j--; } while (v[j] > pivot);

        if (i >= j) return j;

        troca(&v[i], &v[j]);
    }
}

void Quick_Sort_V3(int v[], int low, int high) {

    int stack[1000000];
    int top = -1;

    stack[++top] = low;
    stack[++top] = high;

    while (top >= 0) {
        high = stack[top--];
        low  = stack[top--];

        if (low >= high) continue;

        int p = particiona3(v, low, high);

        // ordem dos intervalos: menores primeiro
        if (p - low < high - (p + 1)) {

            if (low < p) {
                stack[++top] = low;
                stack[++top] = p;
            }
            if (p + 1 < high) {
                stack[++top] = p + 1;
                stack[++top] = high;
            }

        } else {

            if (p + 1 < high) {
                stack[++top] = p + 1;
                stack[++top] = high;
            }
            if (low < p) {
                stack[++top] = low;
                stack[++top] = p;
            }
        }
    }
}

void quick_v3_wrapper(int v[], int n) {
    if (n > 0)
        Quick_Sort_V3(v, 0, n - 1);
}

#include "quick_sort.h"
#include <stdlib.h>

static void troca(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static int particiona2(int arr[], int low, int high) {

    int mid = low + (high - low) / 2;

    // mediana de três
    if (arr[low] > arr[mid]) troca(&arr[low], &arr[mid]);
    if (arr[low] > arr[high]) troca(&arr[low], &arr[high]);
    if (arr[mid] > arr[high]) troca(&arr[mid], &arr[high]);

    troca(&arr[mid], &arr[low]);
    int pivot = arr[low];

    int i = low - 1;
    int j = high + 1;

    while (1) {
        do { i++; } while (arr[i] < pivot);
        do { j--; } while (arr[j] > pivot);

        if (i >= j) return j;

        troca(&arr[i], &arr[j]);
    }
}

void Quick_Sort_V2(int arr[], int low, int high) {

    int stack[1000000];
    int top = -1;

    // empilha intervalo inicial
    stack[++top] = low;
    stack[++top] = high;

    while (top >= 0) {
        high = stack[top--];
        low = stack[top--];

        if (low >= high) continue;

        int p = particiona2(arr, low, high);

        // empilhar intervalos menores primeiro (para reduzir profundidade)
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

void quick_v2_wrapper(int arr[], int n) {
    if (n > 0)
        Quick_Sort_V2(arr, 0, n - 1);
}

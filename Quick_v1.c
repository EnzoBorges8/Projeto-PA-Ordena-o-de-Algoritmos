#include "quick_sort.h"
#include <stdlib.h>

static void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Partição (Hoare) usando arr[low] como pivô */
static int particiona1(int arr[], int low, int high) {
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

/* Versão simples e recursiva (pivô = primeiro elemento) */
void Quick_Sort_V1(int arr[], int low, int high) {
    if (low < high) {
        int pi = particiona1(arr, low, high);
        Quick_Sort_V1(arr, low, pi);
        Quick_Sort_V1(arr, pi + 1, high);
    }
}

/* Wrapper compatível com main */
void quick_v1_wrapper(int arr[], int n) {
    if (n > 0) Quick_Sort_V1(arr, 0, n - 1);
}
#include "selection_sort.h"

void selectionSort(int *vet, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (vet[j] < vet[min])
                min = j;
        }
        if (min != i) {
            int temp = vet[i];
            vet[i] = vet[min];
            vet[min] = temp;
        }
    }
}

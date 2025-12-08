#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

// -------------------------------------------------------------
// TROCA
// -------------------------------------------------------------
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// -------------------------------------------------------------
// MIN_HEAPIFY
// -------------------------------------------------------------
void MIN_HEAPIFY(int* arr, int n, int i) {
    while (1) {
        int smallest = i;
        int left = 2*i + 1;
        int right = 2*i + 2;

        if (left < n && arr[left] < arr[smallest])
            smallest = left;
        if (right < n && arr[right] < arr[smallest])
            smallest = right;

        if (smallest != i) {
            swap(&arr[i], &arr[smallest]);
            i = smallest;
        } else {
            break;
        }
    }
}

// -------------------------------------------------------------
// BUILD_MIN_HEAP
// -------------------------------------------------------------
void BUILD_MIN_HEAP(int* arr, int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        MIN_HEAPIFY(arr, n, i);
}

// -------------------------------------------------------------
// HEAP_MINIMUM
// -------------------------------------------------------------
int HEAP_MINIMUM(int* arr) {
    return arr[0];
}

// -------------------------------------------------------------
// HEAP_EXTRACT_MIN
// -------------------------------------------------------------
int HEAP_EXTRACT_MIN(int* arr, int* n) {
    if (*n < 1) {
        printf("Heap underflow!\n");
        return -1;
    }

    int min = arr[0];
    arr[0] = arr[*n - 1];
    (*n)--;

    MIN_HEAPIFY(arr, *n, 0);

    return min;
}

// -------------------------------------------------------------
// HEAP_DECREASE_KEY
// -------------------------------------------------------------
void HEAP_DECREASE_KEY(int* arr, int i, int newKey) {
    if (newKey > arr[i]) {
        printf("Erro: nova chave é maior que a atual!\n");
        return;
    }

    arr[i] = newKey;

    while (i > 0 && arr[(i-1)/2] > arr[i]) {
        swap(&arr[i], &arr[(i-1)/2]);
        i = (i-1)/2;
    }
}

// -------------------------------------------------------------
// MIN_HEAP_INSERT
// -------------------------------------------------------------
void MIN_HEAP_INSERT(int* arr, int* n, int key) {
    arr[*n] = INT_MAX;
    (*n)++;
    HEAP_DECREASE_KEY(arr, *n - 1, key);
}

// -------------------------------------------------------------
// GERADORES
// -------------------------------------------------------------
void generate_random(int* arr, int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000000;
}

void generate_ascending(int* arr, int n) {
    for (int i = 0; i < n; i++)
        arr[i] = i;
}

void generate_descending(int* arr, int n) {
    for (int i = 0; i < n; i++)
        arr[i] = n - i - 1;
}

// -------------------------------------------------------------
// IMPRIMIR (limitado para vetores grandes)
// -------------------------------------------------------------
void print_array(int* arr, int n) {
    if (n > 1000) {
        printf("[Vetor muito grande (%d elementos), exibindo só primeiros 20]\n", n);
        for (int i = 0; i < 20; i++)
            printf("%d ", arr[i]);
        printf("...\n");
        return;
    }

    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// -------------------------------------------------------------
// MAIN
// -------------------------------------------------------------
int main() {
    int opcao, n, tipo;
    int* arr;

    srand(time(NULL));

    do {
        printf("\n========== MENU HEAP MINIMO ==========\n");
        printf("1 - Criar Heap Minimo (BUILD_MIN_HEAP)\n");
        printf("2 - Retornar menor elemento (HEAP_MINIMUM)\n");
        printf("3 - Extrair menor elemento (HEAP_EXTRACT_MIN)\n");
        printf("4 - Insert (MIN_HEAP_INSERT)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 0) break;

        printf("Tamanho (10 a 1000000): ");
        scanf("%d", &n);

        arr = (int*) malloc((n + 5) * sizeof(int));

        printf("Tipo do vetor:\n1 - Crescente\n2 - Decrescente\n3 - Aleatorio\nEscolha: ");
        scanf("%d", &tipo);

        if (tipo == 1) generate_ascending(arr, n);
        else if (tipo == 2) generate_descending(arr, n);
        else generate_random(arr, n);

        switch (opcao) {

            case 1:
                printf("\nVetor antes do heap:\n");
                print_array(arr, n);

                BUILD_MIN_HEAP(arr, n);

                printf("\nHeap minimo criado:\n");
                print_array(arr, n);
                break;

            case 2:
                BUILD_MIN_HEAP(arr, n);
                printf("Menor elemento: %d\n", HEAP_MINIMUM(arr));
                break;

            case 3:
                BUILD_MIN_HEAP(arr, n);
                printf("Heap antes:\n");
                print_array(arr, n);

                printf("Elemento extraido: %d\n", HEAP_EXTRACT_MIN(arr, &n));

                printf("Heap depois:\n");
                print_array(arr, n);
                break;

            case 4: {
                int key;
                BUILD_MIN_HEAP(arr, n);

                printf("Digite valor para inserir: ");
                scanf("%d", &key);

                MIN_HEAP_INSERT(arr, &n, key);

                printf("\nHeap depois da insercao:\n");
                print_array(arr, n);
                break;
            }
        }

        free(arr);

    } while (opcao != 0);

    return 0;
}

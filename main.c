#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "utils.h"
#include "insertion_sort.h"
#include "bubble_sort.h"
#include "selection_sort.h"
#include "shell_sort.h"
#include "merge_sort.h"
#include "quick_sort.h"
#include "heap_sort_min.h"   // <-- ADICIONADO

int tamanhos[] = {10, 100, 1000, 10000, 100000, 1000000};

#define LIMITE_N_QUADRATIC 10000

static int permiteExecutar(const char *algNome, int n) {
    if ((strcmp(algNome, "insertion_sort") == 0 ||
         strcmp(algNome, "bubble_sort") == 0 ||
         strcmp(algNome, "selection_sort") == 0) && n > LIMITE_N_QUADRATIC)
        return 0;
    return 1;
}

void executarCaso(const char *algoritmo, void (*sortFunc)(int*, int),
                  const char *tipo, int n, void (*gerador)(int, const char*)) {

    char nomeEntrada[200], nomeSaida[200], nomeTempo[200];

    sprintf(nomeEntrada, "%s/entradas/%s/%s_%d.txt", algoritmo, tipo, tipo, n);
    sprintf(nomeSaida,   "%s/saidas/%s/%s_%d_saida.txt", algoritmo, tipo, tipo, n);
    sprintf(nomeTempo,   "%s/tempos/%s/%s_%d_tempo.txt", algoritmo, tipo, tipo, n);

    FILE *f = fopen(nomeEntrada, "r");
    if (f) fclose(f);
    else gerador(n, nomeEntrada);

    int *vet = carregarVetorDoArquivo(n, nomeEntrada);

    clock_t inicio = clock();
    sortFunc(vet, n);
    clock_t fim = clock();

    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    salvarVetorOrdenado(vet, n, nomeSaida);
    salvarTempo(tempo, nomeTempo);

    free(vet);

    printf("✔ %s (%s), n=%d -> %.4lf s\n", algoritmo, tipo, n, tempo);
}

int main() {

    criarDiretorios();
    srand((unsigned)time(NULL));

    int opcao;
    do {
        printf("\n====== MENU PRINCIPAL ======\n");
        printf("1 - Executar algoritmo\n");
        printf("2 - Executar todos automaticamente\n");
        printf("3 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {

            int alg;
            char tipo;
            int n;

            printf("\nEscolha o algoritmo:\n");
            printf("1 - Insertion Sort\n");
            printf("2 - Bubble Sort\n");
            printf("3 - Selection Sort\n");
            printf("4 - Shell Sort\n");
            printf("5 - Merge Sort\n");
            printf("6 - Quick Sort V1\n");
            printf("7 - Quick Sort V2\n");
            printf("8 - Quick Sort V3\n");
            printf("9 - HeapSort Min (MIN_HEAP)\n"); // <-- ADICIONADO
            printf("Opcao: ");
            scanf("%d", &alg);

            printf("\nSelecione o tipo:\n");
            printf("c - Crescente\n");
            printf("d - Decrescente\n");
            printf("r - Randomico\n");
            scanf(" %c", &tipo);

            printf("Tamanho: ");
            scanf("%d", &n);

            void (*sortFunc)(int*, int) = NULL;
            const char *algNome = "";

            if (alg == 1) { sortFunc = insertionSort; algNome = "insertion_sort"; }
            else if (alg == 2) { sortFunc = bubbleSort; algNome = "bubble_sort"; }
            else if (alg == 3) { sortFunc = selectionSort; algNome = "selection_sort"; }
            else if (alg == 4) { sortFunc = shellSort; algNome = "shell_sort"; }
            else if (alg == 5) { sortFunc = mergeSortWrapper; algNome = "merge_sort"; }
            else if (alg == 6) { sortFunc = quick_v1_wrapper; algNome = "quick_v1"; }
            else if (alg == 7) { sortFunc = quick_v2_wrapper; algNome = "quick_v2"; }
            else if (alg == 8) { sortFunc = quick_v3_wrapper; algNome = "quick_v3"; }
            else if (alg == 9) { sortFunc = heapsort_min_wrapper; algNome = "heapsort_min"; } // <-- ADICIONADO
            else { printf("Algoritmo invalido!\n"); continue; }

            if (!permiteExecutar(algNome, n)) {
                char r;
                printf("Algoritmo muito lento para n grande. Continuar? (s/n): ");
                scanf(" %c", &r);
                if (r != 's' && r != 'S') continue;
            }

            if (tipo == 'c') executarCaso(algNome, sortFunc, "crescente", n, gerarArquivoCrescente);
            else if (tipo == 'd') executarCaso(algNome, sortFunc, "decrescente", n, gerarArquivoDecrescente);
            else if (tipo == 'r') executarCaso(algNome, sortFunc, "randomico", n, gerarArquivoRandomico);
            else printf("Tipo invalido\n");

        }

        else if (opcao == 2) {

            const char *algoritmos[] = {
                "insertion_sort", "bubble_sort", "selection_sort",
                "shell_sort", "merge_sort",
                "quick_v1", "quick_v2", "quick_v3",
                "heapsort_min"     // <-- ADICIONADO
            };

            void (*funcoes[])(int*, int) = {
                insertionSort, bubbleSort, selectionSort,
                shellSort, mergeSortWrapper,
                quick_v1_wrapper, quick_v2_wrapper, quick_v3_wrapper,
                heapsort_min_wrapper   // <-- ADICIONADO
            };

            int qtd = sizeof(tamanhos) / sizeof(tamanhos[0]);
            size_t qtdAlg = sizeof(funcoes) / sizeof(funcoes[0]);

            for (size_t a = 0; a < qtdAlg; a++) {
                for (int i = 0; i < qtd; i++) {
                    int n = tamanhos[i];

                    executarCaso(algoritmos[a], funcoes[a], "crescente",  n, gerarArquivoCrescente);
                    executarCaso(algoritmos[a], funcoes[a], "decrescente", n, gerarArquivoDecrescente);
                    executarCaso(algoritmos[a], funcoes[a], "randomico",   n, gerarArquivoRandomico);
                }
            }

            printf("\n✔ Todos finalizados!\n");
        }

    } while (opcao != 3);

    return 0;
}

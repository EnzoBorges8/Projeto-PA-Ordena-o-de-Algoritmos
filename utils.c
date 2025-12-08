#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include "utils.h"

void criarDiretorios() {
    const char* algoritmos[] = {
        "insertion_sort",
        "bubble_sort",
        "selection_sort",
        "shell_sort",
        "merge_sort",
        "quick_v1",
        "quick_v2",
        "quick_v3",
        "heapsort_min"   // <-- ADICIONADO
    };

    const char* tipos[] = {"crescente", "decrescente", "randomico"};
    char caminho[512];

    size_t qtdAlg = sizeof(algoritmos) / sizeof(algoritmos[0]);

    for (size_t a = 0; a < qtdAlg; a++) {

        snprintf(caminho, sizeof(caminho), "%s", algoritmos[a]);
        if (mkdir(caminho, 0755) != 0 && errno != EEXIST) {
            fprintf(stderr, "Erro ao criar diretorio %s: %s\n", caminho, strerror(errno));
            exit(EXIT_FAILURE);
        }

        snprintf(caminho, sizeof(caminho), "%s/entradas", algoritmos[a]);
        mkdir(caminho, 0755);

        snprintf(caminho, sizeof(caminho), "%s/saidas", algoritmos[a]);
        mkdir(caminho, 0755);

        snprintf(caminho, sizeof(caminho), "%s/tempos", algoritmos[a]);
        mkdir(caminho, 0755);

        for (int i = 0; i < 3; i++) {

            snprintf(caminho, sizeof(caminho), "%s/entradas/%s", algoritmos[a], tipos[i]);
            mkdir(caminho, 0755);

            snprintf(caminho, sizeof(caminho), "%s/saidas/%s", algoritmos[a], tipos[i]);
            mkdir(caminho, 0755);

            snprintf(caminho, sizeof(caminho), "%s/tempos/%s", algoritmos[a], tipos[i]);
            mkdir(caminho, 0755);
        }
    }
}

void gerarArquivoCrescente(int n, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "w");
    for (int i = 1; i <= n; i++)
        fprintf(f, "%d\n", i);
    fclose(f);
}

void gerarArquivoDecrescente(int n, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "w");
    for (int i = n; i >= 1; i--)
        fprintf(f, "%d\n", i);
    fclose(f);
}

void gerarArquivoRandomico(int n, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "w");
    for (int i = 0; i < n; i++)
        fprintf(f, "%d\n", rand() % (n * 10));
    fclose(f);
}

int* carregarVetorDoArquivo(int n, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "r");
    if (!f) exit(1);

    int *vet = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
        fscanf(f, "%d", &vet[i]);

    fclose(f);
    return vet;
}

void salvarVetorOrdenado(int *vet, int n, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "w");
    for (int i = 0; i < n; i++)
        fprintf(f, "%d\n", vet[i]);

    fclose(f);
}

void salvarTempo(double tempo, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "w");
    fprintf(f, "Tempo gasto: %.6lf segundos\n", tempo);
    fclose(f);
}

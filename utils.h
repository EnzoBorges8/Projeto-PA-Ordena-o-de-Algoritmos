#ifndef UTILS_H
#define UTILS_H

void criarDiretorios(void);
void gerarArquivoCrescente(int n, const char *nomeArquivo);
void gerarArquivoDecrescente(int n, const char *nomeArquivo);
void gerarArquivoRandomico(int n, const char *nomeArquivo);
int* carregarVetorDoArquivo(int n, const char *nomeArquivo);
void salvarVetorOrdenado(int *vet, int n, const char *nomeArquivo);
void salvarTempo(double tempo, const char *nomeArquivo);

/* Novo: gera arquivos de entrada (e arquivos vazios de saida/tempo) para todos os algoritmos/tipos/tamanhos */
void gerarArquivosPadrao(void);

#endif

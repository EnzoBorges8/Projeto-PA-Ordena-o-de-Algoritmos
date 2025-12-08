#ifndef MAIN_H
#define MAIN_H

//Lê uma opção inteira do usuário com validação de entrada.
int lerOpcao();

// Interface de linha de comando para gerar arquivos de entrada.
void menuGerarArquivos();

// Salva o vetor ordenado e o tempo de execução em um arquivo.
void salvarResultados(const char* tipoArquivo, int tamanho, int* vetor, int elementosCarregados, double tempoExecucao);

void testarInsertionSort();

void menuPrincipal();

void iniciarAplicacao();

#endif

/**
 * UNIVERSIDADE FEDERAL DO PARÁ (UFPA)
 * Instituto de Ciências Exatas e Naturais (ICEN) - Faculdade de Computação (FACOMP)
 * Curso: Bacharelado em Sistemas de Informação
 * Disciplina: Estrutura de Dados
 * Docente: Denis Lima do Rosário
 * 
 * Autor 1: Ponciano Matheus Rodrigues de Lima
 * Data: 11/12/2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordenacao.h"

// Aloca memória para a estrutura do TAD e seu vetor interno
VetorTAD* criar_vetor(int tamanho) {
    VetorTAD *v = (VetorTAD*) malloc(sizeof(VetorTAD));
    if (v == NULL) {
        printf("Erro ao alocar memoria para o TAD.\n");
        exit(1);
    }
    v->dados = (int*) malloc(tamanho * sizeof(int));
    if (v->dados == NULL) {
        printf("Erro ao alocar memoria para os elementos.\n");
        free(v);
        exit(1);
    }
    v->tamanho = tamanho;
    resetar_metricas(v);
    return v;
}

// Libera a memória alocada pelo TAD
void liberar_vetor(VetorTAD *v) {
    if (v != NULL) {
        free(v->dados);
        free(v);
    }
}

// Zera os contadores antes de cada execução
void resetar_metricas(VetorTAD *v) {
    v->comparacoes = 0;
    v->trocas = 0;
    v->tempo_execucao = 0.0;
}

// Preenche o vetor: 1 = Decrescente | 2 = Aleatório
void preencher_vetor(VetorTAD *v, int tipo_disposicao) {
    if (tipo_disposicao == 1) {
        // Ordem decrescente (pior caso para vários algoritmos)
        for (int i = 0; i < v->tamanho; i++) {
            v->dados[i] = v->tamanho - i;
        }
    } else {
        // Valores aleatórios entre 0 e (tamanho * 10 - 1)
        for (int i = 0; i < v->tamanho; i++) {
            v->dados[i] = rand() % (v->tamanho * 10);
        }
    }
}

// Copia o conteúdo de um TAD para outro (preserva o vetor original de entrada)
void copiar_vetor(VetorTAD *origem, VetorTAD *destino) {
    for (int i = 0; i < origem->tamanho; i++) {
        destino->dados[i] = origem->dados[i];
    }
    destino->tamanho = origem->tamanho;
    resetar_metricas(destino);
}

// Imprime os elementos do vetor na tela
void exibir_vetor(const VetorTAD *v, const char *titulo) {
    printf("\n--- %s (Tamanho: %d) ---\n[ ", titulo, v->tamanho);
    for (int i = 0; i < v->tamanho; i++) {
        printf("%d", v->dados[i]);
        if (i < v->tamanho - 1) printf(", ");
    }
    printf(" ]\n");
}

// ============================================================================
// GRUPO 1: INSERTION SORT
// ============================================================================
void insertion_sort(VetorTAD *v) {
    resetar_metricas(v);
    clock_t inicio = clock();

    for (int i = 1; i < v->tamanho; i++) {
        int chave = v->dados[i];
        int j = i - 1;

        while (j >= 0) {
            v->comparacoes++;
            if (v->dados[j] > chave) {
                v->dados[j + 1] = v->dados[j];
                v->trocas++;
                j--;
            } else {
                break;
            }
        }
        v->dados[j + 1] = chave;
    }

    clock_t fim = clock();
    v->tempo_execucao = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
}

// ============================================================================
// GRUPO 2: QUICK SORT (Funções auxiliares + principal)
// ============================================================================
static void trocar_elementos(int *a, int *b, VetorTAD *v) {
    int temp = *a;
    *a = *b;
    *b = temp;
    v->trocas++;
}

static int particionar(VetorTAD *v, int baixo, int alto) {
    // Pivô no meio evita estouro de pilha (O(n^2)) em vetores já ordenados/decrescentes
    int meio = baixo + (alto - baixo) / 2;
    trocar_elementos(&v->dados[meio], &v->dados[alto], v);

    int pivo = v->dados[alto];
    int i = baixo - 1;

    for (int j = baixo; j < alto; j++) {
        v->comparacoes++;
        if (v->dados[j] <= pivo) {
            i++;
            if (i != j) {
                trocar_elementos(&v->dados[i], &v->dados[j], v);
            }
        }
    }
    if ((i + 1) != alto) {
        trocar_elementos(&v->dados[i + 1], &v->dados[alto], v);
    }
    return i + 1;
}

static void quick_sort_recursivo(VetorTAD *v, int baixo, int alto) {
    if (baixo < alto) {
        int pi = particionar(v, baixo, alto);
        quick_sort_recursivo(v, baixo, pi - 1);
        quick_sort_recursivo(v, pi + 1, alto);
    }
}

void quick_sort(VetorTAD *v) {
    resetar_metricas(v);
    clock_t inicio = clock();

    if (v->tamanho > 1) {
        quick_sort_recursivo(v, 0, v->tamanho - 1);
    }

    clock_t fim = clock();
    v->tempo_execucao = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
}

// ============================================================================
// GRUPO 3: COUNTING SORT
// ============================================================================
void counting_sort(VetorTAD *v) {
    resetar_metricas(v);
    clock_t inicio = clock();

    if (v->tamanho <= 1) {
        clock_t fim = clock();
        v->tempo_execucao = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
        return;
    }

    // Encontra o maior elemento para dimensionar o vetor de contagem
    int max = v->dados[0];
    for (int i = 1; i < v->tamanho; i++) {
        v->comparacoes++;
        if (v->dados[i] > max) {
            max = v->dados[i];
        }
    }

    int *contagem = (int*) calloc(max + 1, sizeof(int));
    int *saida = (int*) malloc(v->tamanho * sizeof(int));

    if (contagem == NULL || saida == NULL) {
        printf("Erro de memoria no Counting Sort.\n");
        free(contagem);
        free(saida);
        exit(1);
    }

    // Conta a frequência de cada valor
    for (int i = 0; i < v->tamanho; i++) {
        contagem[v->dados[i]]++;
    }

    // Soma acumulada para determinar as posições finais
    for (int i = 1; i <= max; i++) {
        contagem[i] += contagem[i - 1];
    }

    // Constrói o vetor ordenado (movimentações contabilizadas em trocas)
    for (int i = v->tamanho - 1; i >= 0; i--) {
        saida[contagem[v->dados[i]] - 1] = v->dados[i];
        contagem[v->dados[i]]--;
        v->trocas++;
    }

    // Copia o resultado ordenado de volta para o TAD
    for (int i = 0; i < v->tamanho; i++) {
        v->dados[i] = saida[i];
    }

    free(contagem);
    free(saida);

    clock_t fim = clock();
    v->tempo_execucao = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
}
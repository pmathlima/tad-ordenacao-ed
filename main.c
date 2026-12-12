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

void exibir_metricas(const VetorTAD *v, const char *nome_algoritmo) {
    printf("\n============================================\n");
    printf("RESULTADOS - %s\n", nome_algoritmo);
    printf("============================================\n");
    printf("Tamanho da entrada : %d elementos\n", v->tamanho);
    printf("Tempo de execucao  : %.4f ms\n", v->tempo_execucao);
    printf("Comparacoes        : %lld\n", v->comparacoes);
    printf("Trocas/Movimentos  : %lld\n", v->trocas);
    printf("============================================\n");
}

int main() {
    // Inicia o cronômetro global conforme orientação da OBS do trabalho
    clock_t inicio_programa = clock();
    srand((unsigned int) time(NULL));

    VetorTAD *vetor_original = NULL;
    VetorTAD *vetor_trabalho = NULL;

    int opcao = -1;
    int tamanho_escolhido = 0;
    int disposicao_escolhida = 0;

    while (opcao != 0) {
        printf("\n================ MENU PRINCIPAL ================\n");
        printf("1. Definir quantidade de elementos (10, 100, 1000, 10000)\n");
        printf("2. Definir disposicao inicial (Decrescente ou Aleatorio)\n");
        printf("3. Apresentar vetor de entrada (antes da ordenacao)\n");
        printf("4. Executar algoritmo de ordenacao\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n'); // Limpa buffer em caso de entrada inválida
            continue;
        }

        switch (opcao) {
            case 1: {
                int op_tam;
                printf("\nEscolha o tamanho do vetor:\n");
                printf("1 - 10 elementos\n");
                printf("2 - 100 elementos\n");
                printf("3 - 1.000 elementos\n");
                printf("4 - 10.000 elementos\n");
                printf("Opcao: ");
                scanf("%d", &op_tam);

                if (op_tam == 1) tamanho_escolhido = 10;
                else if (op_tam == 2) tamanho_escolhido = 100;
                else if (op_tam == 3) tamanho_escolhido = 1000;
                else if (op_tam == 4) tamanho_escolhido = 10000;
                else {
                    printf("Opcao de tamanho invalida!\n");
                    break;
                }

                // Se já havia disposição definida, recria o vetor automaticamente
                if (disposicao_escolhida != 0) {
                    liberar_vetor(vetor_original);
                    liberar_vetor(vetor_trabalho);
                    vetor_original = criar_vetor(tamanho_escolhido);
                    vetor_trabalho = criar_vetor(tamanho_escolhido);
                    preencher_vetor(vetor_original, disposicao_escolhida);
                    printf("Vetor atualizado para %d elementos.\n", tamanho_escolhido);
                } else {
                    printf("Tamanho %d selecionado. Agora escolha a disposicao (Opcao 2).\n", tamanho_escolhido);
                }
                break;
            }

            case 2: {
                if (tamanho_escolhido == 0) {
                    printf("\n[Aviso] Escolha primeiro o tamanho do vetor (Opcao 1).\n");
                    break;
                }
                printf("\nEscolha a disposicao inicial dos valores:\n");
                printf("1 - Ordenados decrescentes\n");
                printf("2 - Aleatorios\n");
                printf("Opcao: ");
                scanf("%d", &disposicao_escolhida);

                if (disposicao_escolhida != 1 && disposicao_escolhida != 2) {
                    printf("Opcao invalida!\n");
                    disposicao_escolhida = 0;
                    break;
                }

                liberar_vetor(vetor_original);
                liberar_vetor(vetor_trabalho);

                vetor_original = criar_vetor(tamanho_escolhido);
                vetor_trabalho = criar_vetor(tamanho_escolhido);
                preencher_vetor(vetor_original, disposicao_escolhida);

                clock_t fim_insercao = clock();
                double tempo_setup = ((double)(fim_insercao - inicio_programa) / CLOCKS_PER_SEC) * 1000.0;
                printf("Vetor preenchido com sucesso! (Tempo decorrido ate a insercao: %.2f ms)\n", tempo_setup);
                break;
            }

            case 3: {
                if (vetor_original == NULL) {
                    printf("\n[Aviso] Configure o tamanho (Opcao 1) e a disposicao (Opcao 2) primeiro.\n");
                } else {
                    exibir_vetor(vetor_original, "VETOR DE ENTRADA (NAO ORDENADO)");
                }
                break;
            }

            case 4: {
                if (vetor_original == NULL) {
                    printf("\n[Aviso] Configure o tamanho (Opcao 1) e a disposicao (Opcao 2) primeiro.\n");
                    break;
                }

                int op_alg;
                printf("\nEscolha o algoritmo de ordenacao:\n");
                printf("1 - Insertion Sort (Grupo 1)\n");
                printf("2 - Quick Sort     (Grupo 2)\n");
                printf("3 - Counting Sort  (Grupo 3)\n");
                printf("Opcao: ");
                scanf("%d", &op_alg);

                // Restaura o vetor original antes de rodar o algoritmo escolhido
                copiar_vetor(vetor_original, vetor_trabalho);

                if (op_alg == 1) {
                    insertion_sort(vetor_trabalho);
                    exibir_vetor(vetor_trabalho, "VETOR ORDENADO (INSERTION SORT)");
                    exibir_metricas(vetor_trabalho, "Insertion Sort");
                } else if (op_alg == 2) {
                    quick_sort(vetor_trabalho);
                    exibir_vetor(vetor_trabalho, "VETOR ORDENADO (QUICK SORT)");
                    exibir_metricas(vetor_trabalho, "Quick Sort");
                } else if (op_alg == 3) {
                    counting_sort(vetor_trabalho);
                    exibir_vetor(vetor_trabalho, "VETOR ORDENADO (COUNTING SORT)");
                    exibir_metricas(vetor_trabalho, "Counting Sort");
                } else {
                    printf("Algoritmo invalido!\n");
                }
                break;
            }

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    }

    liberar_vetor(vetor_original);
    liberar_vetor(vetor_trabalho);
    return 0;
}
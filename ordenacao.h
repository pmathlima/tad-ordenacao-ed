/**
 * UNIVERSIDADE FEDERAL DO PARÁ (UFPA)
 * Instituto de Ciências Exatas e Naturais (ICEN) - Faculdade de Computação (FACOMP)
 * Curso: Bacharelado em Sistemas de Informação
 * Disciplina: Estrutura de Dados
 * Docente: Denis Lima do Rosário
 * 
 * Autor 1: Ponciano Matheus Rodrigues de Lima
 * Autor 2: [Nome do seu parceiro de dupla]
 * Data: 11/12/2026
 */

#ifndef ORDENACAO_H
#define ORDENACAO_H

// Estrutura do TAD que encapsula o vetor, tamanho e métricas de desempenho
typedef struct {
    int *dados;
    int tamanho;
    long long comparacoes;
    long long trocas;
    double tempo_execucao; // em milissegundos (ms)
} VetorTAD;

// Funções de gerenciamento do TAD
VetorTAD* criar_vetor(int tamanho);
void liberar_vetor(VetorTAD *v);
void preencher_vetor(VetorTAD *v, int tipo_disposicao);
void copiar_vetor(VetorTAD *origem, VetorTAD *destino);
void exibir_vetor(const VetorTAD *v, const char *titulo);
void resetar_metricas(VetorTAD *v);

// Algoritmos de ordenação (1 de cada grupo solicitado)
void insertion_sort(VetorTAD *v); // Grupo 1
void quick_sort(VetorTAD *v);     // Grupo 2
void counting_sort(VetorTAD *v);  // Grupo 3

#endif
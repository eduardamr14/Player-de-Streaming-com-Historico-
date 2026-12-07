#ifndef FILA_DINAMICA_H
#define FILA_DINAMICA_H

/**
 * FilaDinamica.h
 * Fila dinamica (FIFO) usada para as PROXIMAS musicas a tocar.
 * Protocolo: insercao no fim, remocao no inicio.
 */

#include "musica.h"

/** Elemento da fila: guarda a musica e aponta para o seu sucessor. */
typedef struct ElementoFila {
    Musica dados;
    struct ElementoFila *prox;
} ElementoFila;

/** Fila: "no descritor" com ponteiros para inicio e fim e o tamanho. */
typedef struct Fila {
    ElementoFila *inicio;
    ElementoFila *fim;
    int tamanho;
} Fila;

/** Cria uma fila vazia. Retorna NULL se faltar memoria. */
Fila* cria_fila(void);

/** Libera todos os elementos e a propria fila. */
void libera_fila(Fila *fi);

/** Insere a musica no fim da fila. Retorna 1 em sucesso, 0 em falha. */
int enfilera(Fila *fi, Musica dados);

/**
 * Insere a musica no INICIO da fila (usado ao voltar uma faixa).
 * Retorna 1 em sucesso, 0 em falha.
 */
int enfilera_inicio(Fila *fi, Musica dados);

/**
 * Remove o elemento do inicio e copia a musica removida para *saida.
 * Retorna 1 em sucesso, 0 se a fila for NULL ou estiver vazia.
 */
int desenfilera(Fila *fi, Musica *saida);

/**
 * Consulta o inicio SEM remover. Copia a musica para *saida.
 * Retorna 1 em sucesso, 0 se a fila for NULL ou estiver vazia.
 */
int consulta_inicio(Fila *fi, Musica *saida);

/** Retorna 1 se a fila esta vazia (ou NULL), 0 caso contrario. */
int fila_vazia(Fila *fi);

/** Retorna a quantidade de elementos (0 se a fila for NULL). */
int tamanho_fila(Fila *fi);

/** Imprime a fila do inicio (proxima a tocar) para o fim. */
void imprime_fila(Fila *fi);

#endif

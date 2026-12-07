#ifndef PILHA_DINAMICA_H
#define PILHA_DINAMICA_H

/**
 * PilhaDinamica.h
 * Pilha dinamica (LIFO) usada como HISTORICO de musicas ja tocadas.
 * Protocolo: insercao e remocao ocorrem sempre no topo.
 */

#include "musica.h"

/** Elemento da pilha: guarda a musica e aponta para o seu sucessor. */
typedef struct ElementoPilha {
    Musica dados;
    struct ElementoPilha *prox;
} ElementoPilha;

/** Pilha: aponta para o topo e guarda o tamanho. */
typedef struct Pilha {
    ElementoPilha *topo;
    int tamanho;
} Pilha;

/** Cria uma pilha vazia. Retorna NULL se faltar memoria. */
Pilha* cria_pilha(void);

/** Libera todos os elementos e a propria pilha. */
void libera_pilha(Pilha *pi);

/** Insere a musica no topo. Retorna 1 em sucesso, 0 em falha. */
int push(Pilha *pi, Musica dados);

/**
 * Remove o elemento do topo e copia a musica removida para *saida.
 * Retorna 1 em sucesso, 0 se a pilha for NULL ou estiver vazia.
 */
int pop(Pilha *pi, Musica *saida);

/**
 * Consulta o topo SEM remover. Copia a musica para *saida.
 * Retorna 1 em sucesso, 0 se a pilha for NULL ou estiver vazia.
 */
int consulta_topo(Pilha *pi, Musica *saida);

/** Retorna 1 se a pilha esta vazia (ou NULL), 0 caso contrario. */
int pilha_vazia(Pilha *pi);

/** Retorna a quantidade de elementos (0 se a pilha for NULL). */
int tamanho_pilha(Pilha *pi);

/** Imprime a pilha do topo (mais recente) para a base. */
void imprime_pilha(Pilha *pi);

#endif

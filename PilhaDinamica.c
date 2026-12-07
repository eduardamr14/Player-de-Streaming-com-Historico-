/**
 * PilhaDinamica.c
 * Implementacao da pilha dinamica (LIFO) com lista encadeada.
 * Guarda o historico de musicas tocadas: insere e remove sempre no topo.
 */

#include <stdio.h>
#include <stdlib.h>
#include "PilhaDinamica.h"

Pilha* cria_pilha(void) {
    Pilha *pi = (Pilha*) malloc(sizeof(Pilha));

    if (pi != NULL) {
        pi->topo = NULL;
        pi->tamanho = 0;
    }

    return pi;
}

void libera_pilha(Pilha *pi) {
    if (pi != NULL) {
        ElementoPilha *no;

        while (pi->topo != NULL) {
            no = pi->topo;
            pi->topo = pi->topo->prox;

            free(no->dados.titulo);
            free(no->dados.artista);

            free(no);
        }

        free(pi);
    }
}

int push(Pilha *pi, Musica dados) {
    if (pi == NULL) return 0;

    ElementoPilha *no =
        (ElementoPilha*) malloc(sizeof(ElementoPilha));

    if (no == NULL) return 0;

    no->dados = dados;
    no->prox = pi->topo;

    pi->topo = no;
    pi->tamanho++;

    return 1;
}

int pop(Pilha *pi, Musica *saida) {
    if (pi == NULL || pi->topo == NULL) return 0;

    ElementoPilha *no = pi->topo;

    if (saida != NULL)
        *saida = no->dados;

    pi->topo = no->prox;

    free(no);
    pi->tamanho--;

    return 1;
}

int consulta_topo(Pilha *pi, Musica *saida) {
    if (pi == NULL || pi->topo == NULL || saida == NULL)
        return 0;

    *saida = pi->topo->dados;

    return 1;
}

int pilha_vazia(Pilha *pi) {
    return (pi == NULL || pi->topo == NULL);
}

int tamanho_pilha(Pilha *pi) {
    if (pi == NULL) return 0;

    return pi->tamanho;
}

void imprime_pilha(Pilha *pi) {
    if (pilha_vazia(pi)) {
        printf("  (historico vazio)\n");
        return;
    }

    int pos = 1;

    for (ElementoPilha *no = pi->topo;
         no != NULL;
         no = no->prox) {

        printf("  %d. %s - %s (%d:%02d)%s\n",
               pos,
               no->dados.titulo,
               no->dados.artista,
               no->dados.minutos,
               no->dados.segundos,
               pos == 1 ? "  <- topo (a proxima a voltar)" : "");

        pos++;
    }
}

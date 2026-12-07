/**
 * FilaDinamica.c
 * Implementacao da fila dinamica (FIFO) de musicas.
 */

#include <stdio.h>
#include <stdlib.h>
#include "FilaDinamica.h"

Fila* cria_fila() {
    Fila *fi = (Fila*) malloc(sizeof(Fila));
    if (fi != NULL) {
        fi->inicio = NULL;
        fi->fim = NULL;
        fi->tamanho = 0;   /* malloc nao zera a memoria */
    }
    return fi;
}

void libera_fila(Fila *fi) {
    if (fi != NULL) {
        ElementoFila *aux;

        while (fi->inicio != NULL) {
            aux = fi->inicio;
            fi->inicio = fi->inicio->prox;

            free(aux->dados.titulo);
            free(aux->dados.artista);

            free(aux);
        }

        free(fi);
    }
}

int enfilera(Fila *fi, Musica dados) {
    if (fi == NULL) return 0;

    ElementoFila *novo_elemento = (ElementoFila*) malloc(sizeof(ElementoFila));
    if (novo_elemento == NULL) return 0;

    novo_elemento->dados = dados;
    novo_elemento->prox = NULL;

    if (fi->fim == NULL) {                 /* fila vazia */
        fi->inicio = novo_elemento;        /* primeiro elemento */
    } else {
        fi->fim->prox = novo_elemento;     /* encadeia no ultimo elemento */
    }
    fi->fim = novo_elemento;               /* atualiza o fim */
    fi->tamanho++;

    return 1;
}

int desenfilera(Fila *fi, Musica *saida) {
    if (fi == NULL || fi->inicio == NULL) return 0;

    ElementoFila *atual = fi->inicio;
    if (saida != NULL) *saida = atual->dados;   /* guarda a musica antes do free */
    fi->inicio = fi->inicio->prox;

    if (fi->inicio == NULL) {   /* a fila ficou vazia */
        fi->fim = NULL;         /* evita ponteiro para memoria liberada */
    }

    free(atual);
    fi->tamanho--;

    return 1;
}

int consulta_inicio(Fila *fi, Musica *saida) {
    if (fi == NULL || fi->inicio == NULL || saida == NULL) return 0;

    *saida = fi->inicio->dados;
    return 1;
}

int fila_vazia(Fila *fi) {
    return (fi == NULL || fi->inicio == NULL);
}

int tamanho_fila(Fila *fi) {
    if (fi == NULL) return 0;
    return fi->tamanho;
}

void imprime_fila(Fila *fi) {
    if (fila_vazia(fi)) {
        printf("  (fila vazia)\n");
        return;
    }

    int pos = 1;
    for (ElementoFila *no = fi->inicio; no != NULL; no = no->prox) {
        printf("  %d. %s - %s (%d:%02d)%s\n", pos, no->dados.titulo,
               no->dados.artista, no->dados.minutos,
               no->dados.segundos,
               pos == 1 ? "  <- proxima" : "");
        pos++;
    }
}


/**
 * FilaDinamica.c
 * Implementacao da fila dinamica (FIFO) com lista encadeada.
 * Guarda as proximas musicas a tocar: insere no fim e remove no inicio.
 */

#include <stdio.h>
#include <stdlib.h>
#include "FilaDinamica.h"

Fila* cria_fila(void) {
    Fila *fi = (Fila*) malloc(sizeof(Fila));

    if (fi != NULL) {
        fi->inicio = NULL;
        fi->fim = NULL;
        fi->tamanho = 0;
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

    ElementoFila *novo_elemento =
        (ElementoFila*) malloc(sizeof(ElementoFila));

    if (novo_elemento == NULL) return 0;

    novo_elemento->dados = dados;
    novo_elemento->prox = NULL;

    if (fi->fim == NULL) {
        fi->inicio = novo_elemento;
    } else {
        fi->fim->prox = novo_elemento;
    }

    fi->fim = novo_elemento;
    fi->tamanho++;

    return 1;
}

int enfilera_inicio(Fila *fi, Musica dados) {
    if (fi == NULL) return 0;

    ElementoFila *novo = (ElementoFila*) malloc(sizeof(ElementoFila));

    if (novo == NULL) return 0;

    novo->dados = dados;
    novo->prox = fi->inicio;
    fi->inicio = novo;

    if (fi->fim == NULL) {
        fi->fim = novo;
    }

    fi->tamanho++;

    return 1;
}

int desenfilera(Fila *fi, Musica *saida) {
    if (fi == NULL || fi->inicio == NULL) return 0;

    ElementoFila *atual = fi->inicio;

    if (saida != NULL)
        *saida = atual->dados;

    fi->inicio = fi->inicio->prox;

    if (fi->inicio == NULL) {
        fi->fim = NULL;
    }

    free(atual);
    fi->tamanho--;

    return 1;
}

int consulta_inicio(Fila *fi, Musica *saida) {
    if (fi == NULL || fi->inicio == NULL || saida == NULL)
        return 0;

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

    for (ElementoFila *no = fi->inicio;
         no != NULL;
         no = no->prox) {

        printf("  %d. %s - %s (%d:%02d)%s\n",
               pos,
               no->dados.titulo,
               no->dados.artista,
               no->dados.minutos,
               no->dados.segundos,
               pos == 1 ? "  <- proxima" : "");

        pos++;
    }
}

/**
 * musica.c
 * Implementacao das funcoes do tipo Musica.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "musica.h"

Musica* cria_musica(const char *titulo, const char *artista, int minutos, int segundos) {
    if (titulo == NULL || artista == NULL)
    return NULL;
    Musica *m = (Musica*) malloc(sizeof(Musica));
    if (m == NULL) return NULL;

    m->titulo = (char*) malloc(strlen(titulo) + 1);
    m->artista = (char*) malloc(strlen(artista) + 1);
    if (m->titulo == NULL || m->artista == NULL) {
        free(m->titulo);
        free(m->artista);
        free(m);
        return NULL;
    }

    strcpy(m->titulo, titulo);
    strcpy(m->artista, artista);
    m->minutos = minutos;
    m->segundos = segundos;
    return m;
}

void libera_musica(Musica *m) {
    if (m != NULL) {
        free(m->titulo);
        free(m->artista);
        free(m);
    }
}

void imprime_musica(Musica *m) {
    printf("%s - %s (%d:%02d)", m->titulo, m->artista, m->minutos, m->segundos);
}

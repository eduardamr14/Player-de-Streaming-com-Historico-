#ifndef MUSICA_H
#define MUSICA_H

/**
 * musica.h
 * Define o tipo Musica e as funcoes para criar, liberar e imprimir.
 */

/** Musica: titulo e artista alocados dinamicamente, mais a duracao. */
typedef struct Musica {
    char *titulo;
    char *artista;
    int minutos;
    int segundos;
} Musica;

/** Aloca uma musica (e copia os textos). Retorna NULL se faltar memoria. */
Musica* cria_musica(const char *titulo, const char *artista, int minutos, int segundos);

/** Libera a musica e seus textos. */
void libera_musica(Musica *m);

/** Imprime "titulo - artista (m:ss)". */
void imprime_musica(Musica *m);

#endif

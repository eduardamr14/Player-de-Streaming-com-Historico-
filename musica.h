#ifndef MUSICA_H
#define MUSICA_H

/**
 * musica.h
 * Define o tipo de dado armazenado tanto na Fila quanto na Pilha.
 */

#define TAM_TEXTO 100

/**
 * Musica: dado guardado em cada Elemento das estruturas.
 * A musica e guardada POR VALOR dentro do Elemento (copia), entao nao ha
 * risco de dois ponteiros apontarem para a mesma memoria (double free).
 */
typedef struct Musica {
    char titulo[TAM_TEXTO];
    char artista[TAM_TEXTO];
    int minutos;             /* duracao: minutos */
    int segundos;            /* duracao: segundos (0 a 59) */
} Musica;

#endif


#include <stdio.h>
#include <stdlib.h>
#include "FilaDinamica.h"
#include "PilhaDinamica.h"

/* ---------- Leitura de texto ---------- */

static char* le_texto(const char *rotulo) {
    printf("%s", rotulo);

    int tamanho = 1;
    int quantidade = 0;

    char *texto = malloc(tamanho * sizeof(char));

    if (texto == NULL) return NULL;

    int c;

    while ((c = getchar()) != '\n' && c != EOF) {

        if (quantidade + 1 >= tamanho) {
            tamanho *= 2;

            char *temp = realloc(texto, tamanho * sizeof(char));

            if (temp == NULL) {
                free(texto);
                return NULL;
            }

            texto = temp;
        }

        texto[quantidade] = (char)c;
        quantidade++;
    }

    texto[quantidade] = '\0';

    return texto;
}

/* ---------- Adicionar musica ---------- */

static Musica* le_musica(void) {

    char *titulo = le_texto("Titulo: ");

    if (titulo == NULL) return NULL;

    char *artista = le_texto("Artista: ");

    if (artista == NULL) {
        free(titulo);
        return NULL;
    }

    char *entrada = le_texto("Duracao - minutos: ");

    if (entrada == NULL) {
        free(titulo);
        free(artista);
        return NULL;
    }

    int minutos = atoi(entrada);
    free(entrada);

    entrada = le_texto("Duracao - segundos (0 a 59): ");

    if (entrada == NULL) {
        free(titulo);
        free(artista);
        return NULL;
    }

    int segundos = atoi(entrada);
    free(entrada);

    if (titulo[0] == '\0' ||
        minutos < 0 ||
        segundos < 0 ||
        segundos > 59 ||
        (minutos == 0 && segundos == 0)) {

        free(titulo);
        free(artista);

        return NULL;
    }

    Musica *nova = cria_musica(titulo, artista, minutos, segundos);

    free(titulo);
    free(artista);

    return nova;
}

/* ---------- Player ---------- */

static Musica* player(Fila *fi, Pilha *pi, Musica *atual) {

    printf("\n==============================\n");
    printf("TOCANDO AGORA: ");

    if (atual != NULL)
        imprime_musica(atual);
    else
        printf("(nenhuma)");

    printf("\n\nProximas:\n");
    imprime_fila(fi);

    printf("\nVer historico? (s/n): ");

    int resp = getchar();

    while (getchar() != '\n' && !feof(stdin));

    if (resp == 's' || resp == 'S') {
        printf("\nHistorico:\n");
        imprime_pilha(pi);
    }

    printf("\n[D] Proxima  [E] Anterior  [A] Adicionar  [Q] Sair\n");
    printf("Escolha: ");

    int tecla = getchar();

    while (getchar() != '\n' && !feof(stdin));

    if (tecla == 'q' || tecla == 'Q')
        return atual;

    if (tecla == 'd' || tecla == 'D') {

        Musica *proxima = desenfilera(fi);

        if (proxima == NULL) {
            printf("A fila esta vazia.\n");
        } else {

            if (atual != NULL && !push(pi, atual))
                libera_musica(atual);

            atual = proxima;
        }

    } else if (tecla == 'e' || tecla == 'E') {

       Musica anterior;

if (!pop(pi, &anterior)) {
    printf("O historico esta vazio.\n");
} else {
    libera_musica(atual);

    atual = malloc(sizeof(Musica));

    if (atual == NULL) {
        free(anterior.titulo);
        free(anterior.artista);

        printf("Erro de memoria.\n");
        return NULL;
    }

    *atual = anterior;
}

    } else if (tecla == 'a' || tecla == 'A') {

        Musica *nova = le_musica();

        if (nova == NULL || !enfilera(fi, nova)) {
            libera_musica(nova);
            printf("Dados invalidos. Musica nao adicionada.\n");
        } else {
            printf("Adicionada a fila.\n");
        }
    }

    return player(fi, pi, atual);
}

/* ---------- Funcao principal ---------- */

int main(void) {

    Fila *fi = cria_fila();
    Pilha *pi = cria_pilha();

    if (fi == NULL || pi == NULL) {

        printf("Erro: memoria insuficiente.\n");

        libera_fila(fi);
        libera_pilha(pi);

        return 1;
    }

    enfilera(fi, cria_musica(
        "Dilemas da Vida Moderna", "Carol Biazin", 3, 7));

    enfilera(fi, cria_musica(
        "Hip Hop Phile", "BTS", 4, 17));

    enfilera(fi, cria_musica(
        "Candy Rain", "Soul for Real", 4, 32));

    enfilera(fi, cria_musica(
        "Taj Mahal", "Jorge Ben Jor", 8, 59));

    enfilera(fi, cria_musica(
        "Prey", "The Neighbourhood", 4, 43));

    enfilera(fi, cria_musica(
        "Bumb n' Grind", "R.Kelly", 4, 16));

    enfilera(fi, cria_musica(
        "Oh! Darling", "The Beatles", 3, 28));

    enfilera(fi, cria_musica(
        "Do For Love", "2Pac", 4, 23));

    Musica *atual = desenfilera(fi);

    atual = player(fi, pi, atual);

    libera_musica(atual);
    libera_fila(fi);
    libera_pilha(pi);

    return 0;
}

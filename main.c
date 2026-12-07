
/**
 * main.c
 * Player de streaming com historico.
 *
 * Usa uma FILA (FIFO) para as proximas musicas e uma PILHA (LIFO)
 * para o historico de musicas ja tocadas.
 *
 * Comandos: D: proxima | E: anterior | A: adicionar | Q: sair
 */

#include <stdio.h>
#include <stdlib.h>
#include "FilaDinamica.h"
#include "PilhaDinamica.h"

/* ---------- Limpar entrada ---------- */

/**
 * Descarta os caracteres restantes da linha digitada no teclado,
 * ate encontrar '\n' ou EOF.
 */
static void limpa_linha(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}

/* ---------- Leitura de texto ---------- */

/**
 * Le uma linha de texto do teclado, com tamanho dinamico (realloc).
 * @param rotulo Texto exibido antes da leitura.
 * @return String alocada (o chamador deve dar free) ou NULL em caso
 *         de erro de memoria ou fim de entrada (EOF).
 */
static char* le_texto(const char *rotulo) {
    printf("%s", rotulo);

    int tamanho = 1;
    int quantidade = 0;
    int c;

    char *texto = malloc(tamanho * sizeof(char));

    if (texto == NULL) return NULL;

    while ((c = getchar()) != '\n' && c != EOF) {

        if (quantidade + 1 >= tamanho) {
            tamanho *= 2;

            char *temp = realloc(
                texto, tamanho * sizeof(char)
            );

            if (temp == NULL) {
                free(texto);
                return NULL;
            }

            texto = temp;
        }

        texto[quantidade] = (char)c;
        quantidade++;
    }

    if (c == EOF && quantidade == 0) {
        free(texto);
        return NULL;
    }

    texto[quantidade] = '\0';

    return texto;
}

/* ---------- Adicionar musica ---------- */

/**
 * Le do teclado os dados de uma nova musica (titulo, artista e duracao)
 * e valida os valores digitados.
 * @return Musica alocada (liberar com libera_musica) ou NULL se os
 *         dados forem invalidos ou faltar memoria.
 */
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

    Musica *nova = cria_musica(
        titulo, artista, minutos, segundos
    );

    free(titulo);
    free(artista);

    return nova;
}

/* ---------- Adicionar musica inicial ---------- */

/**
 * Cria uma musica e a insere no fim da fila (usada para carregar as
 * musicas iniciais do player).
 * @param fi Fila de destino.
 * @param titulo Titulo da musica.
 * @param artista Nome do artista.
 * @param minutos Minutos da duracao.
 * @param segundos Segundos da duracao (0 a 59).
 * @return 1 em sucesso, 0 em falha.
 */
static int adiciona_inicial(
    Fila *fi,
    const char *titulo,
    const char *artista,
    int minutos,
    int segundos
) {
    Musica *m = cria_musica(
        titulo, artista, minutos, segundos
    );

    if (m == NULL) return 0;

    if (!enfilera(fi, *m)) {
        libera_musica(m);
        return 0;
    }

    free(m);

    return 1;
}

/* ---------- Player ---------- */

/**
 * Executa o menu do player: mostra a musica atual, a fila e, se
 * solicitado, o historico. Trata as teclas D (proxima), E (anterior),
 * A (adicionar) e Q (sair). Repete ate o usuario sair ou a entrada acabar.
 * @param fi Fila com as proximas musicas.
 * @param pi Pilha com o historico de musicas tocadas.
 * @param atual Musica que esta tocando no momento.
 * @return Musica que estava tocando ao encerrar (o chamador deve liberar).
 */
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
    if (resp == EOF) return atual;
    if (resp != '\n') limpa_linha();

    if (resp == 's' || resp == 'S') {
        printf("\nHistorico:\n");
        imprime_pilha(pi);
    }

    printf("\n[D] Proxima  [E] Anterior  [A] Adicionar  [Q] Sair\n");
    printf("Escolha: ");

    int tecla = getchar();
    if (tecla == EOF) return atual;
    if (tecla != '\n') limpa_linha();

    if (tecla == 'q' || tecla == 'Q')
        return atual;

    /* ---------- PROXIMA MUSICA ---------- */

    if (tecla == 'd' || tecla == 'D') {

        if (fila_vazia(fi)) {
            printf("A fila esta vazia.\n");
        } else {

            Musica *proxima = malloc(sizeof(Musica));

            if (proxima == NULL) {
                printf("Erro de memoria.\n");

            } else if (atual != NULL && !push(pi, *atual)) {

                free(proxima);
                printf("Nao foi possivel atualizar o historico.\n");

            } else if (!desenfilera(fi, proxima)) {

                /* Desfaz a insercao no historico. */
                if (atual != NULL) {
                    Musica recuperada;
                    pop(pi, &recuperada);
                }

                free(proxima);
                printf("Nao foi possivel avancar a musica.\n");

            } else {

                free(atual);

                atual = proxima;
            }
        }

    /* ---------- MUSICA ANTERIOR ---------- */

    } else if (tecla == 'e' || tecla == 'E') {

        Musica *anterior = malloc(sizeof(Musica));

        if (anterior == NULL) {
            printf("Erro de memoria.\n");

        } else if (!pop(pi, anterior)) {

            free(anterior);
            printf("O historico esta vazio.\n");

                } else if (!enfilera_inicio(fi, *atual)) {

            /* Desfaz o pop: devolve a musica ao historico. */
            push(pi, *anterior);
            free(anterior);
            printf("Nao foi possivel voltar a musica.\n");

        } else {

            /* A musica atual voltou ao inicio da fila; */
            free(atual);

            /* A musica recuperada volta ao player. */
            atual = anterior;
        }
    /* ---------- ADICIONAR MUSICA ---------- */

    } else if (tecla == 'a' || tecla == 'A') {

        Musica *nova = le_musica();

        if (nova == NULL) {
            printf("Dados invalidos. Musica nao adicionada.\n");

        } else if (!enfilera(fi, *nova)) {

            libera_musica(nova);
            printf("Nao foi possivel adicionar a musica.\n");

        } else {

            free(nova);

            printf("Adicionada a fila.\n");
        }
    }

    return player(fi, pi, atual);
}

/* ---------- Funcao principal ---------- */

/**
 * Cria a fila e a pilha, carrega as musicas iniciais, inicia o player
 * e libera toda a memoria ao final.
 * @return 0 em sucesso, 1 em caso de erro.
 */
int main(void) {

    Fila *fi = cria_fila();
    Pilha *pi = cria_pilha();

    if (fi == NULL || pi == NULL) {
        printf("Erro: memoria insuficiente.\n");

        libera_fila(fi);
        libera_pilha(pi);

        return 1;
    }

    /* Musicas iniciais */

    if (!adiciona_inicial(fi,
        "Dilemas da Vida Moderna", "Carol Biazin", 3, 7) ||

        !adiciona_inicial(fi,
        "Hip Hop Phile", "BTS", 4, 17) ||

        !adiciona_inicial(fi,
        "Candy Rain", "Soul for Real", 4, 32) ||

        !adiciona_inicial(fi,
        "Taj Mahal", "Jorge Ben Jor", 8, 59) ||

        !adiciona_inicial(fi,
        "Prey", "The Neighbourhood", 4, 43) ||

        !adiciona_inicial(fi,
        "Bumb n' Grind", "R.Kelly", 4, 16) ||

        !adiciona_inicial(fi,
        "Oh! Darling", "The Beatles", 3, 28) ||

        !adiciona_inicial(fi,
        "Do For Love", "2Pac", 4, 23)) {

        printf("Erro ao carregar as musicas.\n");

        libera_fila(fi);
        libera_pilha(pi);

        return 1;
    }

    /* Inicia com a primeira musica */

    Musica *atual = malloc(sizeof(Musica));

    if (atual == NULL || !desenfilera(fi, atual)) {

        printf("Erro ao iniciar o player.\n");

        free(atual);
        libera_fila(fi);
        libera_pilha(pi);

        return 1;
    }

    atual = player(fi, pi, atual);

    /* Libera toda a memoria utilizada */

    libera_musica(atual);
    libera_fila(fi);
    libera_pilha(pi);

    return 0;
}

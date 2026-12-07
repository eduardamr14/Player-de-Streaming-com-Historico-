/**
 * main.c
 * Player de Streaming com Historico.
 *
 * - Fila  (FilaDinamica)  -> proximas musicas a tocar (FIFO)
 * - Pilha (PilhaDinamica) -> historico de musicas ja tocadas (LIFO)
 *
 * Proxima : push(atual) na pilha + desenfilera() da fila
 * Voltar  : pop() da pilha vira a musica atual
 */

#include <stdio.h>
#include <string.h>
#include "FilaDinamica.h"
#include "PilhaDinamica.h"

/* ---------- Funcoes auxiliares de entrada/saida ---------- */

/** Le uma linha do teclado e remove o '\n' final. */
static void le_texto(const char *rotulo, char *destino, int tam) {
    printf("%s", rotulo);
    if (fgets(destino, tam, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

/** Le um inteiro do teclado (retorna -1 se a entrada for invalida). */
static int le_inteiro(const char *rotulo) {
    char linha[32];
    int valor;
    printf("%s", rotulo);
    if (fgets(linha, sizeof(linha), stdin) == NULL) return -1;
    if (sscanf(linha, "%d", &valor) != 1) return -1;
    return valor;
}

static void imprime_musica(Musica m) {
    printf("%s - %s (%d:%02d)", m.titulo, m.artista,
           m.minutos, m.segundos);
}

/**
 * Catalogo inicial: estas musicas ja entram na fila ao abrir o player.
 * Para trocar ou acrescentar musicas, basta editar esta lista
 * (titulo, artista, minutos, segundos). Nao ha limite de quantidade:
 * o programa conta sozinho quantas musicas existem aqui.
 */
static const Musica catalogo[] = {
    {"Evidencias",          "Chitaozinho e Xororo", 4, 30},
    {"Garota de Ipanema",   "Tom Jobim",            3, 0},
    {"Aquarela",            "Toquinho",             4, 0},
    {"Cheia de Manias",     "Raca Negra",           3, 50},
    {"Trem-Bala",           "Ana Vilela",           3, 50},
    {"Tempo Perdido",       "Legiao Urbana",        5, 0},
    {"Facil",               "Jota Quest",           4, 0},
    {"Anna Julia",          "Los Hermanos",         3, 10}
};

/** Coloca todas as musicas do catalogo na fila de proximas. */
static void carrega_catalogo(Fila *fi) {
    int total = sizeof(catalogo) / sizeof(catalogo[0]);
    for (int i = 0; i < total; i++) {
        enfilera(fi, catalogo[i]);
    }
}

static void mostra_menu(void) {
    printf("\n=========== PLAYER ===========\n");
    printf(" 1 - Adicionar musica a fila\n");
    printf(" 2 - Proxima musica\n");
    printf(" 3 - Voltar para a musica anterior\n");
    printf(" 4 - Ver musica atual\n");
    printf(" 5 - Ver fila de proximas\n");
    printf(" 6 - Ver historico\n");
    printf(" 0 - Sair\n");
    printf("==============================\n");
}

/* ---------- Programa principal ---------- */

int main(void) {
    Fila *fi = cria_fila();       /* proximas musicas */
    Pilha *pi = cria_pilha();     /* historico */
    if (fi == NULL || pi == NULL) {
        printf("Erro: memoria insuficiente.\n");
        libera_fila(fi);
        libera_pilha(pi);
        return 1;
    }

    carrega_catalogo(fi);         /* musicas ja entram na fila */

    Musica atual;
    int tem_atual = 0;            /* 1 se ha musica tocando */
    int opcao;

    do {
        mostra_menu();
        opcao = le_inteiro("Opcao: ");

        switch (opcao) {
        case 1: {
            Musica m;
            le_texto("Titulo: ", m.titulo, TAM_TEXTO);
            le_texto("Artista: ", m.artista, TAM_TEXTO);
            m.minutos = le_inteiro("Duracao - minutos: ");
            m.segundos = le_inteiro("Duracao - segundos (0 a 59): ");
            if (m.titulo[0] == '\0' || m.minutos < 0 ||
                m.segundos < 0 || m.segundos > 59) {
                printf("Dados invalidos. Musica nao adicionada.\n");
            } else if (enfilera(fi, m)) {
                printf("Adicionada a fila: ");
                imprime_musica(m);
                printf("\n");
            } else {
                printf("Erro ao adicionar (memoria insuficiente).\n");
            }
            break;
        }

        case 2: {  /* PROXIMA */
            Musica proxima;
            if (!desenfilera(fi, &proxima)) {
                printf("A fila esta vazia. Nao ha proxima musica.\n");
                break;
            }
            if (tem_atual && !push(pi, atual)) {
                printf("Erro ao salvar no historico.\n");
            }
            atual = proxima;
            tem_atual = 1;
            printf("Tocando agora: ");
            imprime_musica(atual);
            printf("\n");
            break;
        }

        case 3: {  /* VOLTAR */
            Musica anterior;
            if (!pop(pi, &anterior)) {
                printf("O historico esta vazio. Nao ha musica anterior.\n");
                break;
            }
            /* A musica atual e descartada ao voltar (decisao de projeto). */
            atual = anterior;
            tem_atual = 1;
            printf("Voltando para: ");
            imprime_musica(atual);
            printf("\n");
            break;
        }

        case 4:
            if (tem_atual) {
                printf("Tocando agora: ");
                imprime_musica(atual);
                printf("\n");
            } else {
                printf("Nenhuma musica tocando.\n");
            }
            break;

        case 5:
            printf("Fila de proximas (%d):\n", tamanho_fila(fi));
            imprime_fila(fi);
            break;

        case 6:
            printf("Historico (%d):\n", tamanho_pilha(pi));
            imprime_pilha(pi);
            break;

        case 0:
            printf("Encerrando...\n");
            break;

        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    libera_fila(fi);
    libera_pilha(pi);
    return 0;
}

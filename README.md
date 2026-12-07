# Player de Streaming com Histórico

**Autora:** Eduarda Moura Ramos

## 🎯 Objetivo

Este projeto tem como objetivo desenvolver um player de streaming musical utilizando a linguagem C e estruturas de dados dinâmicas para gerenciar a reprodução das músicas e manter o histórico de execução.

A aplicação permite gerenciar uma fila de reprodução, navegar entre as músicas e consultar o histórico de faixas executadas, demonstrando na prática o funcionamento e a utilidade das estruturas de dados em uma situação do cotidiano.

## 🎵 Aplicação prática

O projeto simula o funcionamento de um player de streaming musical, semelhante a plataformas como Spotify e YouTube Music.

Nesse contexto, a fila organiza as próximas músicas que serão reproduzidas, enquanto a pilha mantém o histórico das faixas executadas, permitindo consultar e recuperar músicas anteriores.

## ⚙️ Funcionalidades

- O player já inicia com 8 músicas carregadas na fila.
- Adicionar músicas à fila de reprodução.
- Reproduzir as músicas na ordem em que foram adicionadas.
- Avançar para a próxima música.
- Voltar para a música anterior (a música que estava tocando retorna ao início da fila).
- Consultar o histórico de reprodução.
- Exibir as músicas que estão aguardando para tocar.

## 🧩 Estruturas de dados utilizadas

O projeto utiliza duas estruturas de dados, ambas implementadas de forma dinâmica, com alocação de memória e utilização de nós encadeados.

### Fila (FIFO)

A fila é utilizada para armazenar as próximas músicas que serão reproduzidas.

Sua implementação dinâmica permite adicionar e remover músicas por meio de nós encadeados, sem a necessidade de definir um tamanho fixo para a estrutura.

O funcionamento segue o princípio FIFO (*First In, First Out*), ou seja, a primeira música adicionada é a primeira a ser reproduzida. Além da inserção no fim e da remoção no início, a fila possui uma operação para inserir no início (`enfilera_inicio`), usada quando o usuário volta para a música anterior, para que a faixa que estava tocando não seja perdida.

### Pilha (LIFO)

A pilha é utilizada para armazenar o histórico de músicas reproduzidas.

Sua implementação também utiliza alocação dinâmica de memória e nós encadeados, permitindo armazenar as faixas executadas.

Seu funcionamento segue o princípio LIFO (*Last In, First Out*), permitindo que a última música reproduzida seja a primeira a ser recuperada quando o usuário deseja voltar.

## 📁 Organização dos arquivos

- `main.c` — contém a execução principal e a interação com o usuário.
- `musica.c` — contém as funções de criação, liberação e exibição das músicas.
- `musica.h` — contém a definição da estrutura de música e seus protótipos.
- `FilaDinamica.c` — contém as operações da fila.
- `FilaDinamica.h` — contém a definição da fila e seus protótipos.
- `PilhaDinamica.c` — contém as operações da pilha.
- `PilhaDinamica.h` — contém a definição da pilha e seus protótipos.

## ▶️ Como executar

O projeto pode ser compilado e executado em qualquer ambiente que possua o compilador GCC instalado, incluindo Linux, macOS e Windows (via MinGW ou WSL).

**1. Compile os arquivos**

No terminal, execute o comando correspondente ao seu ambiente:

Linux, macOS, GitHub Codespaces ou WSL:

```bash
gcc main.c musica.c FilaDinamica.c PilhaDinamica.c -o player
```

Windows (MinGW):

```bash
gcc main.c musica.c FilaDinamica.c PilhaDinamica.c -o player.exe
```

**2. Execute o programa**

Linux, macOS, GitHub Codespaces ou WSL:

```bash
./player
```

Windows (MinGW):

```bash
player.exe
```

## 🎮 Comandos do programa

| Tecla | Função |
|---|---|
| D | Avançar para a próxima música |
| E | Voltar para a música anterior |
| A | Adicionar uma música à fila |
| Q | Encerrar o programa |

As teclas aceitam maiúsculas e minúsculas. A cada rodada, o programa também pergunta se você deseja ver o histórico (`s` ou `n`).

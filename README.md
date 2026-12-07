# Player de Streaming com Histórico

## Objetivo

Este projeto tem como objetivo desenvolver um player de streaming musical utilizando a linguagem C e estruturas de dados dinâmicas para gerenciar a reprodução das músicas e manter o histórico de execução.

A aplicação permite gerenciar uma fila de reprodução, navegar entre as músicas e consultar o histórico de faixas executadas, demonstrando na prática o funcionamento e a utilidade das estruturas de dados em uma situação do cotidiano.

## Funcionalidades

- Adicionar músicas à fila de reprodução.
- Reproduzir as músicas na ordem em que foram adicionadas.
- Avançar para a próxima música.
- Voltar para a música anterior.
- Consultar o histórico de reprodução.
- Exibir as músicas que estão aguardando para tocar.

## Estruturas de dados utilizadas

O projeto utiliza duas estruturas de dados:

### Fila (FIFO)

A fila é utilizada para armazenar as próximas músicas que serão reproduzidas.

O funcionamento segue o princípio FIFO (*First In, First Out*), ou seja, a primeira música adicionada é a primeira a ser reproduzida.

### Pilha (LIFO)

A pilha é utilizada para armazenar o histórico de músicas reproduzidas.

Seu funcionamento segue o princípio LIFO (*Last In, First Out*), permitindo que a última música reproduzida seja a primeira a ser recuperada quando o usuário deseja voltar.

## Organização dos arquivos

- `main.c` — contém a execução principal e a interação com o usuário.
- `musica.c` — contém as funções de criação, liberação e exibição das músicas.
- `musica.h` — contém a definição da estrutura de música e seus protótipos.
- `FilaDinamica.c` — contém as operações da fila.
- `FilaDinamica.h` — contém a definição da fila e seus protótipos.
- `PilhaDinamica.c` — contém as operações da pilha.
- `PilhaDinamica.h` — contém a definição da pilha e seus protótipos.

## Como executar

O projeto pode ser executado pelo terminal do GitHub Codespaces, utilizando o compilador GCC.

Primeiro, compile os arquivos com o comando:

```bash
gcc main.c musica.c FilaDinamica.c PilhaDinamica.c -o player
```

Em seguida, execute o programa:

```bash
./player
```

## Comandos do programa

| Tecla | Função |
|---|---|
| D | Avançar para a próxima música |
| E | Voltar para a música anterior |
| A | Adicionar uma música à fila |
| Q | Encerrar o programa |

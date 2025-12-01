#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura da sala (no da arvore)
typedef struct Sala {
    char nome[40];
    struct Sala *esq;
    struct Sala *dir;
} Sala;

// criaSala(): cria dinamicamente uma sala
Sala* criarSala(const char* nome) {
    Sala* nova = (Sala*)malloc(sizeof(Sala));
    if (!nova) {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }
    strcpy(nova->nome, nome);
    nova->esq = NULL;
    nova->dir = NULL;
    return nova;
}

// explorarSalas(): mostra os caminhos antes e permite navegar
void explorarSalas(Sala* atual) {
    char opcao;

    while (atual != NULL) {
        printf("\n============================\n");
        printf("Voce esta na sala: %s\n", atual->nome);
        printf("============================\n");

        // Mostra caminhos disponiveis antes da escolha
        printf("Caminhos disponiveis:\n");
        if (atual->esq != NULL)
            printf("  Esquerda (e): %s\n", atual->esq->nome);
        else
            printf("  Esquerda: nenhum caminho\n");

        if (atual->dir != NULL)
            printf("  Direita (d): %s\n", atual->dir->nome);
        else
            printf("  Direita: nenhum caminho\n");

        // Chegou em uma sala sem saidas
        if (atual->esq == NULL && atual->dir == NULL) {
            printf("Esta sala nao possui saidas. Exploracao encerrada.\n");
            return;
        }

        // Menu de acao
        printf("\nEscolha uma opcao:\n");
        printf("  (e) Ir para esquerda\n");
        printf("  (d) Ir para direita\n");
        printf("  (s) Sair da exploracao\n");
        printf("Opcao: ");

        scanf(" %c", &opcao);

        if (opcao == 'e' && atual->esq != NULL) {
            atual = atual->esq;
        }
        else if (opcao == 'd' && atual->dir != NULL) {
            atual = atual->dir;
        }
        else if (opcao == 's') {
            printf("Exploracao finalizada pelo jogador.\n");
            return;
        }
        else {
            printf("Opcao invalida.\n");
        }
    }
}

// main(): cria o mapa da mansao
int main() {

    // Criacao da arvore (mapa da mansao)
    Sala* hall = criarSala("Hall de entrada");

    hall->esq = criarSala("Sala de estar");
    hall->dir = criarSala("Cozinha");

    hall->esq->esq = criarSala("Biblioteca");
    hall->esq->dir = criarSala("Jardim");

    hall->dir->esq = criarSala("Despensa");
    hall->dir->dir = criarSala("Garagem");

    printf("Bem vindo ao jogo Detetive!\n");
    printf("Explore a mansao e descubra seus misterios.\n");

    explorarSalas(hall);

    return 0;
}

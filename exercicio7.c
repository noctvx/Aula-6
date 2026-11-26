
#include <stdio.h>
#include <stdlib.h>

// Estrutura de cada nó
typedef struct No {
    int dado;
    struct No *proximo;
} No;

// Exibe os elementos da lista
void exibir(No *inicio) {
    No *atual = inicio;

    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }

    printf("NULL\n");
}

// Insere um elemento mantendo a ordem crescente
void inserirOrdenado(No **inicio, int valor) {

    // Cria um novo nó
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->dado = valor;

    // Verifica se a lista está vazia
    // ou se o valor deve entrar no início
    if (*inicio == NULL || valor <= (*inicio)->dado) {

        novo->proximo = *inicio;
        *inicio = novo;

        return;
    }

    // Procura a posição correta
    No *atual = *inicio;

    while (atual->proximo != NULL &&
           atual->proximo->dado < valor) {

        atual = atual->proximo;
    }

    // Conecta o novo nó na posição encontrada
    novo->proximo = atual->proximo;
    atual->proximo = novo;
}

int main() {
    No *inicio = NULL;

    int quantidade, valor;

    printf("Quantos elementos deseja inserir? ");
    scanf("%d", &quantidade);

    // Recebe os valores do usuário
    for (int i = 0; i < quantidade; i++) {

        printf("Digite o %d valor: ", i + 1);
        scanf("%d", &valor);

        inserirOrdenado(&inicio, valor);

        printf("Lista atual: ");
        exibir(inicio);
    }

    printf("\nLista final em ordem crescente:\n");
    exibir(inicio);

    // Libera a memória utilizada
    while (inicio != NULL) {
        No *aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }

    return 0;
}

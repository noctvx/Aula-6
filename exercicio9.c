
#include <stdio.h>
#include <stdlib.h>

// Estrutura de cada nó da lista
typedef struct No {
    int dado;
    struct No *proximo;
} No;

// Insere um valor no final da lista
void inserirFinal(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->dado = valor;
    novo->proximo = NULL;

    // Se a lista estiver vazia, o novo nó será o primeiro
    if (*inicio == NULL) {
        *inicio = novo;
        return;
    }

    // Percorre até encontrar o último nó
    No *atual = *inicio;

    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    // Conecta o último nó ao novo
    atual->proximo = novo;
}

// Exibe os elementos da lista
void exibirLista(No *inicio) {
    No *atual = inicio;

    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }

    printf("NULL\n");
}

// Une a Lista 2 ao final da Lista 1
void unirListas(No **lista1, No *lista2) {

    // Se a Lista 1 estiver vazia, recebe a Lista 2
    if (*lista1 == NULL) {
        *lista1 = lista2;
        return;
    }

    // Encontra o último nó da Lista 1
    No *atual = *lista1;

    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    // Conecta a Lista 1 ao início da Lista 2
    atual->proximo = lista2;
}

// Libera a memória utilizada pela lista
void liberarLista(No **inicio) {
    No *atual;

    while (*inicio != NULL) {
        atual = *inicio;
        *inicio = (*inicio)->proximo;
        free(atual);
    }
}

int main() {
    No *lista1 = NULL;
    No *lista2 = NULL;

    int quantidade, valor;

    // Preenchimento da Lista 1
    printf("Quantos elementos tera a Lista 1? ");
    scanf("%d", &quantidade);

    for (int i = 0; i < quantidade; i++) {
        printf("Digite um valor: ");
        scanf("%d", &valor);
        inserirFinal(&lista1, valor);
    }

    // Preenchimento da Lista 2
    printf("\nQuantos elementos tera a Lista 2? ");
    scanf("%d", &quantidade);

    for (int i = 0; i < quantidade; i++) {
        printf("Digite um valor: ");
        scanf("%d", &valor);
        inserirFinal(&lista2, valor);
    }

    // Exibe as listas antes da união
    printf("\nLista 1: ");
    exibirLista(lista1);

    printf("Lista 2: ");
    exibirLista(lista2);

    // Realiza a união das listas
    unirListas(&lista1, lista2);

    // Exibe o resultado
    printf("\nLista apos a uniao: ");
    exibirLista(lista1);

    // Libera toda a memória
    liberarLista(&lista1);

    return 0;
}

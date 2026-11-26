
#include <stdio.h>
#include <stdlib.h>

// Estrutura de cada nó
typedef struct No {
    int dado;
    struct No *proximo;
} No;

// Função para exibir a lista
void exibir(No *inicio) {
    No *atual = inicio;

    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }

    printf("NULL\n");
}

// Função para inserir no final
void inserirFinal(No **inicio, int valor) {

    // Cria um novo nó
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->dado = valor;
    novo->proximo = NULL;

    // Verifica se a lista está vazia
    if (*inicio == NULL) {
        *inicio = novo;
        return;
    }

    // Percorre a lista até o último elemento
    No *atual = *inicio;

    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    // Conecta o novo nó ao final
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

        inserirFinal(&inicio, valor);

        printf("Lista atual: ");
        exibir(inicio);
    }

    // Libera a memória
    while (inicio != NULL) {
        No *aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }

    return 0;
}

/*O algoritmo de inserção no final é o que percorre a lista,
 Pois precisa encontrar o último elemento para conectar o novo nó.
 Já a inserção no início não precisa percorrer a lista, pois utiliza diretamente o ponteiro inicial.*/
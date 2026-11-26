
#include <stdio.h>
#include <stdlib.h>

// Estrutura de cada nó
typedef struct No {
    int dado;
    struct No *proximo;
} No;

// Função para inserir no final
void inserirFinal(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->dado = valor;
    novo->proximo = NULL;

    if (*inicio == NULL) {
        *inicio = novo;
        return;
    }

    No *atual = *inicio;

    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    atual->proximo = novo;
}

// Função para buscar um valor na lista
No *buscar(No *inicio, int valor) {
    No *atual = inicio;
    int posicao = 1;

    while (atual != NULL) {

        if (atual->dado == valor) {
            printf("Elemento encontrado na posicao %d!\n", posicao);
            return atual;
        }

        atual = atual->proximo;
        posicao++;
    }

    printf("Elemento nao encontrado!\n");
    return NULL;
}

int main() {
    No *inicio = NULL;
    No *resultado;

    int quantidade, valor, procurado;

    printf("Quantos elementos deseja inserir? ");
    scanf("%d", &quantidade);

    // Recebe os elementos do usuário
    for (int i = 0; i < quantidade; i++) {
        printf("Digite o %d valor: ", i + 1);
        scanf("%d", &valor);

        inserirFinal(&inicio, valor);
    }

    // Solicita o valor que será procurado
    printf("\nDigite o valor que deseja buscar: ");
    scanf("%d", &procurado);

    // Realiza a busca
    resultado = buscar(inicio, procurado);

    // Verifica se encontrou o elemento
    if (resultado != NULL) {
        printf("Valor encontrado: %d\n", resultado->dado);
        printf("Endereco do no: %p\n", (void *)resultado);
    }

    // Libera a memória
    while (inicio != NULL) {
        No *aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }

    return 0;
}

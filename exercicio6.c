
#include <stdio.h>
#include <stdlib.h>

// Estrutura de cada nó
typedef struct No {
    int dado;
    struct No *proximo;
} No;

// Insere elementos no final da lista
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

// Exibe os elementos da lista
void exibir(No *inicio) {
    No *atual = inicio;

    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }

    printf("NULL\n");
}

// Calcula todas as estatísticas em uma única passagem
void estatisticas(No *inicio) {

    if (inicio == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    int quantidade = 0;
    int soma = 0;

    // Inicializa maior e menor com o primeiro valor
    int maior = inicio->dado;
    int menor = inicio->dado;

    No *atual = inicio;

    // Percorre a lista apenas uma vez
    while (atual != NULL) {

        quantidade++;
        soma += atual->dado;

        if (atual->dado > maior) {
            maior = atual->dado;
        }

        if (atual->dado < menor) {
            menor = atual->dado;
        }

        atual = atual->proximo;
    }

    float media = (float)soma / quantidade;

    // Exibe os resultados
    printf("\n--- ESTATISTICAS DA LISTA ---\n");
    printf("Quantidade: %d\n", quantidade);
    printf("Maior valor: %d\n", maior);
    printf("Menor valor: %d\n", menor);
    printf("Soma: %d\n", soma);
    printf("Media: %.2f\n", media);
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
    }

    printf("\nLista: ");
    exibir(inicio);

    // Calcula as estatísticas
    estatisticas(inicio);

    // Libera a memória
    while (inicio != NULL) {
        No *aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }

    return 0;
}

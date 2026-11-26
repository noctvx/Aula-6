
#include <stdio.h>
#include <stdlib.h>

// Estrutura de cada nó da lista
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

// Função para inserir no início
void inserirInicio(No **inicio, int valor) {

    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->dado = valor;

    // Conecta ao primeiro elemento atual
    novo->proximo = *inicio;

    // Atualiza o início da lista
    *inicio = novo;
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

        inserirInicio(&inicio, valor);

        printf("Lista atual: ");
        exibir(inicio);
    }

    // Libera toda a memória utilizada
    while (inicio != NULL) {
        No *aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }

    return 0;
}

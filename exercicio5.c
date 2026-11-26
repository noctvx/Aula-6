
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

// Exibe todos os elementos
void exibir(No *inicio) {
    No *atual = inicio;

    if (atual == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }

    printf("NULL\n");
}

// Remove o primeiro elemento
void removerInicio(No **inicio) {
    if (*inicio == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    No *aux = *inicio;

    *inicio = aux->proximo;

    free(aux);

    printf("Primeiro elemento removido!\n");
}

// Remove o último elemento
void removerFinal(No **inicio) {
    if (*inicio == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    No *atual = *inicio;

    // Caso exista apenas um elemento
    if (atual->proximo == NULL) {
        free(atual);
        *inicio = NULL;

        printf("Ultimo elemento removido!\n");
        return;
    }

    // Percorre até o penúltimo nó
    while (atual->proximo->proximo != NULL) {
        atual = atual->proximo;
    }

    free(atual->proximo);
    atual->proximo = NULL;

    printf("Ultimo elemento removido!\n");
}

// Remove um valor específico
void removerValor(No **inicio, int valor) {
    if (*inicio == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    No *atual = *inicio;
    No *anterior = NULL;

    // Procura o valor na lista
    while (atual != NULL && atual->dado != valor) {
        anterior = atual;
        atual = atual->proximo;
    }

    // Verifica se o valor existe
    if (atual == NULL) {
        printf("Valor nao encontrado!\n");
        return;
    }

    // Se o elemento estiver no início
    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);

    printf("Valor removido!\n");
}

int main() {
    No *inicio = NULL;

    int quantidade, valor, opcao;

    printf("Quantos elementos deseja inserir? ");
    scanf("%d", &quantidade);

    // Cadastro dos elementos
    for (int i = 0; i < quantidade; i++) {
        printf("Digite o %d valor: ", i + 1);
        scanf("%d", &valor);

        inserirFinal(&inicio, valor);
    }

    printf("\nLista inicial: ");
    exibir(inicio);

    // Menu de remoção
    do {
        printf("\n--- MENU DE REMOCAO ---\n");
        printf("1 - Remover inicio\n");
        printf("2 - Remover final\n");
        printf("3 - Remover valor especifico\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                removerInicio(&inicio);
                break;

            case 2:
                removerFinal(&inicio);
                break;

            case 3:
                printf("Digite o valor que deseja remover: ");
                scanf("%d", &valor);

                removerValor(&inicio, valor);
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

        // Exibe a lista após cada operação
        if (opcao >= 1 && opcao <= 3) {
            printf("Lista atualizada: ");
            exibir(inicio);
        }

    } while (opcao != 0);

    // Libera toda a memória restante
    while (inicio != NULL) {
        No *aux = inicio;
        inicio = inicio->proximo;
        free(aux);
    }

    return 0;
}

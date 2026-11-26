
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura de cada contato
typedef struct Contato {
    char nome[50];
    char telefone[20];

    struct Contato *proximo;
} Contato;

// Função para cadastrar contatos
void cadastrar(Contato **inicio) {

    // Aloca memória para um novo contato
    Contato *novo = malloc(sizeof(Contato));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    printf("\nDigite o nome: ");
    scanf(" %49[^\n]", novo->nome);

    printf("Digite o telefone: ");
    scanf(" %19s", novo->telefone);

    // Insere o contato no início da lista
    novo->proximo = *inicio;
    *inicio = novo;

    printf("\nContato cadastrado com sucesso!\n");
}

// Função para listar todos os contatos
void listar(Contato *inicio) {

    if (inicio == NULL) {
        printf("\nNenhum contato cadastrado!\n");
        return;
    }

    printf("\n--- LISTA DE CONTATOS ---\n");

    Contato *atual = inicio;

    while (atual != NULL) {

        printf("\nNome: %s\n", atual->nome);
        printf("Telefone: %s\n", atual->telefone);

        atual = atual->proximo;
    }
}

// Função para buscar um contato pelo nome
void buscar(Contato *inicio) {

    char nome[50];

    printf("\nDigite o nome que deseja buscar: ");
    scanf(" %49[^\n]", nome);

    Contato *atual = inicio;

    while (atual != NULL) {

        // Compara os nomes
        if (strcmp(atual->nome, nome) == 0) {

            printf("\nContato encontrado!\n");
            printf("Nome: %s\n", atual->nome);
            printf("Telefone: %s\n", atual->telefone);

            return;
        }

        atual = atual->proximo;
    }

    printf("\nContato nao encontrado!\n");
}

// Função para remover um contato pelo nome
void remover(Contato **inicio) {

    char nome[50];

    printf("\nDigite o nome do contato que deseja remover: ");
    scanf(" %49[^\n]", nome);

    Contato *atual = *inicio;
    Contato *anterior = NULL;

    // Procura o contato na lista
    while (atual != NULL &&
           strcmp(atual->nome, nome) != 0) {

        anterior = atual;
        atual = atual->proximo;
    }

    // Verifica se encontrou
    if (atual == NULL) {
        printf("\nContato nao encontrado!\n");
        return;
    }

    // Remove o primeiro elemento
    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    // Libera a memória do contato
    free(atual);

    printf("\nContato removido com sucesso!\n");
}

// Libera toda a memória utilizada
void liberar(Contato **inicio) {

    while (*inicio != NULL) {

        Contato *aux = *inicio;

        *inicio = (*inicio)->proximo;

        free(aux);
    }
}

int main() {

    Contato *inicio = NULL;

    int opcao;

    do {

        printf("\n===== AGENDA TELEFONICA =====\n");
        printf("1 - Cadastrar contato\n");
        printf("2 - Buscar contato\n");
        printf("3 - Remover contato\n");
        printf("4 - Listar contatos\n");
        printf("0 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                cadastrar(&inicio);
                break;

            case 2:
                buscar(inicio);
                break;

            case 3:
                remover(&inicio);
                break;

            case 4:
                listar(inicio);
                break;

            case 0:
                liberar(&inicio);
                printf("\nMemoria liberada. Programa encerrado!\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura de cada tarefa
typedef struct Tarefa {
    int id;
    char descricao[100];
    int concluida;

    struct Tarefa *proximo;
} Tarefa;

// Localiza uma tarefa pelo ID
Tarefa *buscarTarefa(Tarefa *inicio, int id) {
    Tarefa *atual = inicio;

    while (atual != NULL) {
        if (atual->id == id) {
            return atual;
        }

        atual = atual->proximo;
    }

    return NULL;
}

// Cadastra uma nova tarefa
void cadastrarTarefa(Tarefa **inicio) {
    int id;

    printf("\nDigite o ID da tarefa: ");
    scanf("%d", &id);

    // Verifica se o ID já existe
    if (buscarTarefa(*inicio, id) != NULL) {
        printf("\nJa existe uma tarefa com esse ID!\n");
        return;
    }

    Tarefa *nova = malloc(sizeof(Tarefa));

    if (nova == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    nova->id = id;

    printf("Digite a descricao da tarefa: ");
    scanf(" %99[^\n]", nova->descricao);

    nova->concluida = 0;

    // Insere a tarefa no inicio da lista
    nova->proximo = *inicio;
    *inicio = nova;

    printf("\nTarefa cadastrada com sucesso!\n");
}

// Lista todas as tarefas
void listarTarefas(Tarefa *inicio) {
    Tarefa *atual = inicio;

    if (atual == NULL) {
        printf("\nNenhuma tarefa cadastrada!\n");
        return;
    }

    printf("\n===== LISTA DE TAREFAS =====\n");

    while (atual != NULL) {
        printf("\nID: %d\n", atual->id);
        printf("Descricao: %s\n", atual->descricao);

        if (atual->concluida == 1) {
            printf("Status: Concluida\n");
        } else {
            printf("Status: Pendente\n");
        }

        atual = atual->proximo;
    }
}

// Busca e exibe uma tarefa pelo ID
void localizarTarefa(Tarefa *inicio) {
    int id;

    printf("\nDigite o ID da tarefa: ");
    scanf("%d", &id);

    Tarefa *encontrada = buscarTarefa(inicio, id);

    if (encontrada == NULL) {
        printf("\nTarefa nao encontrada!\n");
    } else {
        printf("\nTarefa encontrada!\n");
        printf("ID: %d\n", encontrada->id);
        printf("Descricao: %s\n", encontrada->descricao);

        if (encontrada->concluida == 1) {
            printf("Status: Concluida\n");
        } else {
            printf("Status: Pendente\n");
        }
    }
}

// Marca uma tarefa como concluida
void concluirTarefa(Tarefa *inicio) {
    int id;

    printf("\nDigite o ID da tarefa: ");
    scanf("%d", &id);

    Tarefa *encontrada = buscarTarefa(inicio, id);

    if (encontrada == NULL) {
        printf("\nTarefa nao encontrada!\n");
        return;
    }

    encontrada->concluida = 1;

    printf("\nTarefa marcada como concluida!\n");
}

// Remove uma tarefa da lista
void removerTarefa(Tarefa **inicio) {
    int id;

    printf("\nDigite o ID da tarefa que deseja remover: ");
    scanf("%d", &id);

    Tarefa *atual = *inicio;
    Tarefa *anterior = NULL;

    // Procura a tarefa
    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("\nTarefa nao encontrada!\n");
        return;
    }

    // Se for o primeiro nó
    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);

    printf("\nTarefa removida com sucesso!\n");
}

// Libera toda a memoria da lista
void liberarMemoria(Tarefa **inicio) {
    Tarefa *atual;

    while (*inicio != NULL) {
        atual = *inicio;
        *inicio = (*inicio)->proximo;

        free(atual);
    }
}

// Programa principal
int main() {
    Tarefa *inicio = NULL;
    int opcao;

    do {
        printf("\n===== GERENCIADOR DE TAREFAS =====\n");
        printf("1 - Cadastrar tarefa\n");
        printf("2 - Listar tarefas\n");
        printf("3 - Localizar tarefa\n");
        printf("4 - Marcar como concluida\n");
        printf("5 - Remover tarefa\n");
        printf("0 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarTarefa(&inicio);
                break;

            case 2:
                listarTarefas(inicio);
                break;

            case 3:
                localizarTarefa(inicio);
                break;

            case 4:
                concluirTarefa(inicio);
                break;

            case 5:
                removerTarefa(&inicio);
                break;

            case 0:
                liberarMemoria(&inicio);
                printf("\nMemoria liberada. Programa encerrado!\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

// Estrutura do nó da lista
typedef struct No {
    int valor;
    struct No *anterior;
    struct No *proximo;
} No;

No *criarNo(int valor) {
    No *novo = (No *) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }

    novo->valor = valor;
    novo->anterior = NULL;
    novo->proximo = NULL;

    return novo;
}

void inserirInicio(No **inicio, int valor) {
    No *novo = criarNo(valor);

    novo->proximo = *inicio;

    if (*inicio != NULL) {
        (*inicio)->anterior = novo;
    }

    *inicio = novo;

    printf("Valor %d inserido no inicio da lista.\n", valor);
}

void inserirFinal(No **inicio, int valor) {
    No *novo = criarNo(valor);

    if (*inicio == NULL) {
        *inicio = novo;
        printf("Valor %d inserido no final da lista.\n", valor);
        return;
    }

    No *atual = *inicio;

    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    atual->proximo = novo;
    novo->anterior = atual;

    printf("Valor %d inserido no final da lista.\n", valor);
}

int tamanhoLista(No *inicio) {
    int tamanho = 0;

    while (inicio != NULL) {
        tamanho++;
        inicio = inicio->proximo;
    }

    return tamanho;
}

void inserirPosicao(No **inicio, int valor, int posicao) {
    int tamanho = tamanhoLista(*inicio);

    if (posicao < 1 || posicao > tamanho + 1) {
        printf("Posicao invalida!\n");
        return;
    }

   
    if (posicao == 1) {
        inserirInicio(inicio, valor);
        return;
    }

    
    if (posicao == tamanho + 1) {
        inserirFinal(inicio, valor);
        return;
    }

    No *novo = criarNo(valor);
    No *atual = *inicio;

    for (int i = 1; i < posicao; i++) {
        atual = atual->proximo;
    }

    novo->anterior = atual->anterior;
    novo->proximo = atual;

    atual->anterior->proximo = novo;
    atual->anterior = novo;

    printf("Valor %d inserido na posicao %d.\n", valor, posicao);
}

void removerPosicao(No **inicio, int posicao) {
    int tamanho = tamanhoLista(*inicio);

    if (*inicio == NULL) {
        printf("A lista esta vazia!\n");
        return;
    }

    if (posicao < 1 || posicao > tamanho) {
        printf("Posicao invalida!\n");
        return;
    }

    No *atual = *inicio;

    for (int i = 1; i < posicao; i++) {
        atual = atual->proximo;
    }

    if (atual->anterior != NULL) {
        atual->anterior->proximo = atual->proximo;
    } else {
  
        *inicio = atual->proximo;
    }

   
    if (atual->proximo != NULL) {
        atual->proximo->anterior = atual->anterior;
    }

    printf("Valor %d removido da posicao %d.\n",
           atual->valor, posicao);

    free(atual);
}


int buscar(No *inicio, int valor) {
    int posicao = 1;

    while (inicio != NULL) {

        if (inicio->valor == valor) {
            return posicao;
        }

        inicio = inicio->proximo;
        posicao++;
    }

    return -1;
}

void listar(No *inicio) {
    if (inicio == NULL) {
        printf("\nA lista esta vazia!\n");
        return;
    }

    int posicao = 1;
    No *atual = inicio;

    printf("\n========== LISTA ==========\n");

    while (atual != NULL) {

        printf("\nPosicao: %d\n", posicao);
        printf("Valor: %d\n", atual->valor);

        printf("Endereco do no atual: %p\n", (void *) atual);
        printf("Ponteiro anterior:      %p\n", (void *) atual->anterior);
        printf("Ponteiro proximo:       %p\n", (void *) atual->proximo);

        atual = atual->proximo;
        posicao++;
    }

    printf("\n===========================\n");
}

void liberarLista(No **inicio) {
    No *atual = *inicio;

    while (atual != NULL) {
        No *proximo = atual->proximo;

        free(atual);

        atual = proximo;
    }

    *inicio = NULL;
}

int main() {
    No *inicio = NULL;

    int opcao;
    int valor;
    int posicao;
    int resultado;

    do {

        printf("\n=================================\n");
        printf(" LISTA DUPLAMENTE ENCADEADA\n");
        printf("=================================\n");

        printf("1 - Inserir no inicio\n");
        printf("2 - Inserir em uma posicao\n");
        printf("3 - Inserir no final\n");
        printf("4 - Remover uma posicao\n");
        printf("5 - Buscar valor\n");
        printf("6 - Listar elementos\n");
        printf("0 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                printf("Digite o valor: ");
                scanf("%d", &valor);

                inserirInicio(&inicio, valor);
                break;

            case 2:
                printf("Digite o valor: ");
                scanf("%d", &valor);

                printf("Digite a posicao: ");
                scanf("%d", &posicao);

                inserirPosicao(&inicio, valor, posicao);
                break;

            case 3:
                printf("Digite o valor: ");
                scanf("%d", &valor);

                inserirFinal(&inicio, valor);
                break;

            case 4:
                printf("Digite a posicao que deseja remover: ");
                scanf("%d", &posicao);

                removerPosicao(&inicio, posicao);
                break;

            case 5:
                printf("Digite o valor que deseja buscar: ");
                scanf("%d", &valor);

                resultado = buscar(inicio, valor);

                if (resultado == -1) {
                    printf("Valor %d nao encontrado na lista.\n", valor);
                } else {
                    printf("Valor %d encontrado na posicao %d.\n",
                           valor, resultado);
                }

                break;

            case 6:
                listar(inicio);
                break;

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    liberarLista(&inicio);

    return 0;
}
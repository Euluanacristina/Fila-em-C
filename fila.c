#include <stdio.h>
#include <stdlib.h>


typedef struct No {

    int dado;

    struct No *proximo;

} No;

typedef struct {

    No *inicio; // Ponteiro para o primeiro elemento

    No *fim;    // Ponteiro para o último elemento 

} Fila;


void inicializarFila(Fila *fila) {

    fila->inicio = NULL;

    fila->fim = NULL;

}


// Verifica se a Fila está vazia

int estaVazia(Fila *fila) {

    return (fila->inicio == NULL);

}

// Função para Inserir (Enqueue)

void inserir(Fila *fila, int valor) {

    No *novoNo = (No *)malloc(sizeof(No));

    if (novoNo == NULL) {

        printf(" Erro: Nao foi possivel alocar memmria (Fila Cheia).\n");

        return;

    }

    novoNo->dado = valor;

    novoNo->proximo = NULL;



    if (estaVazia(fila)) {

        // Se a fila estiver vazia, o novo nó é o início e o fim

        fila->inicio = novoNo;

        fila->fim = novoNo;

    } else {

        // Se a fila não estiver vazia, adiciona no fim

        fila->fim->proximo = novoNo;

        fila->fim = novoNo;

    }

    printf(" Elemento %d inserido na fila.\n", valor);

}

// 4. Função para Excluir 

int excluir(Fila *fila) {

    if (estaVazia(fila)) {

        printf(" Erro: A fila esta vazia. Nao e possivel excluir.\n");

        return -1; 

    }

    No *noRemovido = fila->inicio;

    int valorRemovido = noRemovido->dado;

    // O novo início é o próximo nó

    fila->inicio = fila->inicio->proximo;

    // Se a fila ficar vazia após a exclusão, o 'fim' também deve ser NULL

    if (fila->inicio == NULL) {

        fila->fim = NULL;

    }

    free(noRemovido); // Libera a memória do nó removido

    return valorRemovido;

}

// Função para exibir a Fila

void exibirFila(Fila *fila) {

    if (estaVazia(fila)) {

        printf("A fila esta vazia.\n");

        return;

    }

    No *atual = fila->inicio;

    printf("\n Fila: [ ");

    while (atual != NULL) {

        printf("%d ", atual->dado);

        atual = atual->proximo;

    }

    printf("] (Inicio -> Fim)\n");

}

void liberarFila(Fila *fila) {

    while (!estaVazia(fila)) {

        excluir(fila); 

    }

}

int main() {

    Fila minhaFila;

    inicializarFila(&minhaFila);

    int opcao, valor;

    int removido;


    do {

        printf("\n--- Menu da Fila (FIFO) ---\n");

        printf("1.  Inserir elemento\n");

        printf("2.  Excluir elemento\n");

        printf("3.  Exibir Fila\n");

        printf("0.  Sair\n");

        printf("Escolha uma opcao: ");


        // Captura a opção do usuário

        if (scanf("%d", &opcao) != 1) {

            printf("\nOpcao invalida. Limpando buffer...\n");

            // Limpa o buffer de entrada para evitar loop infinito em caso de erro

            while(getchar() != '\n'); 

            opcao = -1; // Força repetição do loop

            continue;

        }

        switch (opcao) {

            case 1:

                printf("Digite o valor inteiro a ser inserido: ");

                // Captura o valor a ser inserido

                if (scanf("%d", &valor) == 1) {

                    inserir(&minhaFila, valor);

                } else {

                    printf("\nEntrada invalida. Apenas numeros inteiros são permitidos.\n");

                    while(getchar() != '\n'); // Limpa buffer

                }

                break;

            case 2:

                removido = excluir(&minhaFila);

                if (removido != -1) {

                    printf("Elemento excluido: %d.\n", removido);

                }

                break;

            case 3:

                exibirFila(&minhaFila);

                break;

            case 0:

                printf("\nEncerrando o programa e liberando memoria...\n");

                break;

            default:

                printf("\nOpcao invalida. Tente novamente.\n");

        }

    } while (opcao != 0);


    liberarFila(&minhaFila); // Garante que toda a memória seja liberada

    return 0;

} 
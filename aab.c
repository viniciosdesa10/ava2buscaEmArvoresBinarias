#include <stdio.h>
#include <stdlib.h>

// --- Estrutura do Nó da Árvore Binária de Busca (ABB) ---
typedef struct No {
    int valor;
    struct No *esquerda;
    struct No *direita;
} No;

// --- Protótipos das Funções ---
No* criarNovoNo(int valor);
No* incluirNo(No* raiz, int valor);
No* removerNo(No* raiz, int valor);
No* encontrarMinimo(No* no);
void buscarPreOrdem(No* raiz);
void buscarEmOrdem(No* raiz);
void buscarPosOrdem(No* raiz);
void exibirMenu();
void liberarArvore(No* raiz);

// --- 1. Funções de Manipulação da Estrutura ---

/**
 * @brief Cria e aloca memória para um novo nó com o valor especificado.
 * @param valor O valor inteiro a ser armazenado no nó.
 * @return Um ponteiro para o novo nó.
 */
No* criarNovoNo(int valor) {
    No* novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }
    novoNo->valor = valor;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

/**
 * @brief Inclui um novo nó na ABB.
 * @param raiz A raiz da subárvore atual.
 * @param valor O valor a ser inserido.
 * @return A nova raiz da subárvore.
 */
No* incluirNo(No* raiz, int valor) {
    if (raiz == NULL) {
        printf("Nó %d incluído com sucesso.\n", valor);
        return criarNovoNo(valor);
    }

    if (valor < raiz->valor) {
        raiz->esquerda = incluirNo(raiz->esquerda, valor);
    } else if (valor > raiz->valor) {
        raiz->direita = incluirNo(raiz->direita, valor);
    } else {
        printf("Valor %d já existe na árvore. Ignorando inclusão.\n", valor);
    }
    return raiz;
}

/**
 * @brief Encontra o nó com o menor valor (sucessor imediato) na subárvore.
 * @param no O nó raiz da subárvore.
 * @return O ponteiro para o nó com o menor valor.
 */
No* encontrarMinimo(No* no) {
    No* atual = no;
    // Percorre a subárvore esquerda até encontrar a folha mais à esquerda
    while (atual && atual->esquerda != NULL) {
        atual = atual->esquerda;
    }
    return atual;
}

/**
 * @brief Remove um nó da ABB.
 * @param raiz A raiz da subárvore atual.
 * @param valor O valor a ser removido.
 * @return A nova raiz da subárvore após a remoção.
 */
No* removerNo(No* raiz, int valor) {
    if (raiz == NULL) {
        printf("Valor %d não encontrado na árvore.\n", valor);
        return raiz;
    }

    // 1. Encontrar o nó a ser removido
    if (valor < raiz->valor) {
        raiz->esquerda = removerNo(raiz->esquerda, valor);
    } else if (valor > raiz->valor) {
        raiz->direita = removerNo(raiz->direita, valor);
    } else {
        // 2. Nó encontrado (raiz->valor == valor)

        // Caso 1: Nó com no máximo um filho (0 ou 1)
        if (raiz->esquerda == NULL) {
            No* temp = raiz->direita;
            printf("Nó %d removido com sucesso.\n", raiz->valor);
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            No* temp = raiz->esquerda;
            printf("Nó %d removido com sucesso.\n", raiz->valor);
            free(raiz);
            return temp;
        }

        // Caso 3: Nó com dois filhos
        // Encontra o sucessor imediato (menor nó na subárvore direita)
        No* temp = encontrarMinimo(raiz->direita);

        // Copia o valor do sucessor imediato para este nó
        raiz->valor = temp->valor;

        // Remove o sucessor imediato (recursivamente)
        raiz->direita = removerNo(raiz->direita, temp->valor);
    }
    return raiz;
}

// --- 2. Funções de Busca em Profundidade ---
// 

/**
 * @brief Percurso em Pré-ordem: Raiz -> Esquerda -> Direita
 * @param raiz A raiz da árvore.
 */
void buscarPreOrdem(No* raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->valor); // Visita a Raiz
        buscarPreOrdem(raiz->esquerda); // Percorre a Esquerda
        buscarPreOrdem(raiz->direita); // Percorre a Direita
    }
}

/**
 * @brief Percurso Em Ordem: Esquerda -> Raiz -> Direita
 * (Resulta nos elementos ordenados na ABB)
 * @param raiz A raiz da árvore.
 */
void buscarEmOrdem(No* raiz) {
    if (raiz != NULL) {
        buscarEmOrdem(raiz->esquerda); // Percorre a Esquerda
        printf("%d ", raiz->valor); // Visita a Raiz
        buscarEmOrdem(raiz->direita); // Percorre a Direita
    }
}

/**
 * @brief Percurso Pós-ordem: Esquerda -> Direita -> Raiz
 * @param raiz A raiz da árvore.
 */
void buscarPosOrdem(No* raiz) {
    if (raiz != NULL) {
        buscarPosOrdem(raiz->esquerda); // Percorre a Esquerda
        buscarPosOrdem(raiz->direita); // Percorre a Direita
        printf("%d ", raiz->valor); // Visita a Raiz
    }
}

// --- 3. Função de Utilidade e Menu Principal ---

/**
 * @brief Exibe o menu de opções.
 */
void exibirMenu() {
    printf("\n*** MENU DE OPCOES - ARVORE BINARIA DE BUSCA ***\n");
    printf("[1] Incluir no\n");
    printf("[2] Remover no\n");
    printf("[3] Buscar pre-ordem \n");
    printf("[4] Buscar em ordem \n");
    printf("[5] Buscar pos-ordem \n");
    printf("[0] Sair do programa\n");
    printf("Escolha uma opcao: ");
}

/**
 * @brief Libera a memória alocada para a árvore (Pós-ordem de desalocação).
 * @param raiz A raiz da árvore.
 */
void liberarArvore(No* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

// --- Função Principal (Main) ---
int main() {
    No* raiz = NULL;
    int opcao, valor;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            // Limpa o buffer de entrada em caso de falha de leitura
            while (getchar() != '\n');
            opcao = -1; // Força um valor inválido
            printf("\nOpçao invalida. Digite um numero de 0 a 5.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                printf("Digite o valor a ser incluido: ");
                scanf("%d", &valor);
                raiz = incluirNo(raiz, valor);
                break;
            case 2:
                if (raiz == NULL) {
                    printf("A arvore esta vazia. Nao e possivel remover.\n");
                    break;
                }
                printf("Digite o valor a ser removido: ");
                scanf("%d", &valor);
                raiz = removerNo(raiz, valor);
                break;
            case 3:
                printf("\nBusca PRE-ORDEM (Raiz, Esquerda, Direita):\n");
                buscarPreOrdem(raiz);
                printf("\n");
                break;
            case 4:
                printf("\nBusca EM ORDEM (Esquerda, Raiz, Direita - Ordenada):\n");
                buscarEmOrdem(raiz);
                printf("\n");
                break;
            case 5:
                printf("\nBusca POS-ORDEM (Esquerda, Direita, Raiz):\n");
                buscarPosOrdem(raiz);
                printf("\n");
                break;
            case 0:
                printf("\nEncerrando o programa. Memoria da arvore liberada.\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);

    liberarArvore(raiz); // Libera toda a memória antes de sair
    return 0;
}
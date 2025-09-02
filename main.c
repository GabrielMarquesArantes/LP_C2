#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30

// Estrutura para descrever um produto
typedef struct Produto {
    char nome[MAX_NAME_LENGTH];
    int codigo;
    double preco;
} Produto;

// Estrutura para o nó da lista encadeada
typedef struct node {
    struct Produto produto;
    struct node* next;
} Node;

// Função para criar um novo nó
Node* create_node(Produto produto) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    new_node->produto = produto;
    new_node->next = NULL;
    return new_node;
}

// Função para adicionar um produto à lista
void add_product(Node** head) {
    Produto produto;
    printf("Digite o nome do produto: ");
    scanf(" %[^\n]", produto.nome); // Lê o nome do produto
    printf("Digite o código do produto: ");
    scanf("%d", &produto.codigo);
    printf("Digite o preço do produto: ");
    scanf("%lf", &produto.preco);

    Node* new_node = create_node(produto);
    new_node->next = *head;
    *head = new_node;
}

// Função para exibir todos os produtos na lista
void display_products(Node* head) {
    Node* current = head;
    if (current == NULL) {
        printf("A lista está vazia.\n");
        return;
    }
    while (current != NULL) {
        printf("Nome: %s\n", current->produto.nome);
        printf("Código: %d\n", current->produto.codigo);
        printf("Preço: %.2f\n", current->produto.preco);
        printf("-----------------------\n");
        current = current->next;
    }
}

// Função para buscar um produto pelo nome
void search_by_name(Node* head) {
    char name[MAX_NAME_LENGTH];
    printf("Digite o nome do produto para buscar: ");
    scanf(" %[^\n]", name);

    Node* current = head;
    while (current != NULL) {
        if (strcmp(current->produto.nome, name) == 0) {
            printf("Produto encontrado:\n");
            printf("Nome: %s\n", current->produto.nome);
            printf("Código: %d\n", current->produto.codigo);
            printf("Preço: %.2f\n", current->produto.preco);
            return;
        }
        current = current->next;
    }
    printf("Produto não encontrado.\n");
}

// Função para liberar toda a memória da lista
void free_list(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    Node* head = NULL;
    int option;

    do {
        printf("Menu:\n");
        printf("1. Adicionar produto\n");
        printf("2. Exibir lista de produtos\n");
        printf("3. Buscar produto por nome\n");
        printf("4. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                add_product(&head);
                break;
            case 2:
                display_products(head);
                break;
            case 3:
                search_by_name(head);
                break;
            case 4:
                free_list(head); // Libera a memória alocada
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (option != 4);

    return 0;
}

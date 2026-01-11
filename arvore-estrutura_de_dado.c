#include <stdio.h>
#include <stdlib.h>

// Definicao do no da arvore
typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// Funcao para criar um novo no
TreeNode *createNode(int data) {
    TreeNode *newNode = (TreeNode *) malloc(sizeof(TreeNode));
    if(newNode == NULL) {
        printf("Erro de alocacao de memoria.\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Funcao para inserir um valor na arvore binaria de busca
TreeNode *insert(TreeNode *root, int data) {
    if(root == NULL)
        return createNode(data);
    if(data < root->data)
        root->left = insert(root->left, data);
    else if(data > root->data)
        root->right = insert(root->right, data);
    // Se o valor ja existe, nao insere
    return root;
}

// Funcao para realizar a busca de um valor na arvore
TreeNode *search(TreeNode *root, int key) {
    if(root == NULL || root->data == key)
        return root;
    if(key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

// Funcao auxiliar para encontrar o no com o menor valor em uma subarvore
TreeNode *minValueNode(TreeNode *node) {
    TreeNode *current = node;
    while(current && current->left != NULL)
        current = current->left;
    return current;
}

// Funcao para remover um no da arvore
TreeNode *deleteNode(TreeNode *root, int data) {
    if(root == NULL)
        return root;

    if(data < root->data)
        root->left = deleteNode(root->left, data);
    else if(data > root->data)
        root->right = deleteNode(root->right, data);
    else {
        // No encontrado; eh o no a ser removido
        // Caso 1: no sem filho ou com um unico filho
        if(root->left == NULL) {
            TreeNode *temp = root->right;
            free(root);
            return temp;
        }
        else if(root->right == NULL) {
            TreeNode *temp = root->left;
            free(root);
            return temp;
        }
        // Caso 2: no com dois filhos; pega o sucessor (menor no da subarvore direita)
        TreeNode *temp = minValueNode(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Funcoes de percurso da arvore
void inOrder(TreeNode *root) {
    if(root != NULL) {
        inOrder(root->left);
        printf("%d ", root->data);
        inOrder(root->right);
    }
}

void preOrder(TreeNode *root) {
    if(root != NULL) {
        printf("%d ", root->data);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(TreeNode *root) {
    if(root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        printf("%d ", root->data);
    }
}

// Funcao para liberar a memoria utilizada pela arvore
void freeTree(TreeNode *root) {
    if(root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Funcao principal com menu de operacoes
int main() {
    TreeNode *root = NULL;
    int choice, value;
    while(1) {
        printf("\nMenu de Operacoes:\n");
        printf("1. Inserir\n");
        printf("2. Buscar\n");
        printf("3. Remover\n");
        printf("4. Exibir in-order\n");
        printf("5. Exibir pre-order\n");
        printf("6. Exibir post-order\n");
        printf("7. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Digite um valor para inserir: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;
            case 2:
                printf("Digite um valor para buscar: ");
                scanf("%d", &value);
                if(search(root, value) != NULL)
                    printf("Valor %d encontrado.\n", value);
                else
                    printf("Valor %d nao encontrado.\n", value);
                break;
            case 3:
                printf("Digite um valor para remover: ");
                scanf("%d", &value);
                root = deleteNode(root, value);
                break;
            case 4:
                printf("Exibindo in-order: ");
                inOrder(root);
                printf("\n");
                break;
            case 5:
                printf("Exibindo pre-order: ");
                preOrder(root);
                printf("\n");
                break;
            case 6:
                printf("Exibindo post-order: ");
                postOrder(root);
                printf("\n");
                break;
            case 7:
                freeTree(root);
                exit(0);
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    }
    return 0;
}

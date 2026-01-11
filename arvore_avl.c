#include <stdio.h>
#include <stdlib.h>

// Definicao do no da arvore AVL
typedef struct AVLNode {
    int key;
    int height;
    struct AVLNode *left;
    struct AVLNode *right;
} AVLNode;

// Funcao que retorna a altura do no
int height(AVLNode *node) {
    if (node == NULL)
        return 0;
    return node->height;
}

// Funcao que retorna o maior entre dois inteiros
int max(int a, int b) {
    return (a > b)? a : b;
}

// Cria um novo no com a chave informada
AVLNode* newNode(int key) {
    AVLNode* node = (AVLNode*) malloc(sizeof(AVLNode));
    if(node == NULL) {
        printf("Erro de alocacao de memoria.\n");
        exit(1);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;  // novo no eh inicialmente folha
    return node;
}

// Rotacao para a direita
AVLNode* rightRotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;

    // Executa a rotacao
    x->right = y;
    y->left = T2;

    // Atualiza as alturas
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    // Retorna a nova raiz
    return x;
}

// Rotacao para a esquerda
AVLNode* leftRotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;

    // Executa a rotacao
    y->left = x;
    x->right = T2;

    // Atualiza as alturas
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    // Retorna a nova raiz
    return y;
}

// Retorna o fator de balanceamento de um no
int getBalance(AVLNode *node) {
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right);
}

// Funcao para inserir uma chave na arvore AVL
AVLNode* insert(AVLNode* node, int key) {
    // Insercao normal na arvore binaria de busca
    if (node == NULL)
        return newNode(key);
    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else // chaves duplicadas nao sao permitidas
        return node;

    // Atualiza a altura deste no
    node->height = 1 + max(height(node->left), height(node->right));

    // Calcula o fator de balanceamento deste no
    int balance = getBalance(node);

    // Caso Left Left
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Caso Right Right
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Caso Left Right
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Caso Right Left
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Retorna o no (inalterado)
    return node;
}

// Funcao auxiliar para encontrar o no com a menor chave na arvore
AVLNode* minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

// Funcao para remover uma chave da arvore AVL
AVLNode* deleteNode(AVLNode* root, int key) {
    // 1. Executa a remocao padrao de uma arvore de busca binaria
    if (root == NULL)
        return root;
    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else { // A chave foi encontrada
        // Caso 1: No com no maximo um filho
        if ((root->left == NULL) || (root->right == NULL)) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (temp == NULL) { // Nao tem filhos (folha)
                temp = root;
                root = NULL;
            } else { // Tem um filho
                *root = *temp;
            }
            free(temp);
        } else { // Caso 2: No com dois filhos
            AVLNode* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }
    // Se a arvore tiver apenas um no, retorna
    if (root == NULL)
        return root;
    // 2. Atualiza a altura do no pai
    root->height = 1 + max(height(root->left), height(root->right));
    // 3. Obtem o fator de balanceamento deste no
    int balance = getBalance(root);
    // 4. Se o no se tornou desbalanceado, entao existem 4 casos
    // Caso LL
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);
    // Caso LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    // Caso RR
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);
    // Caso RL
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

// Percurso in-order da arvore
void inOrder(AVLNode *root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("%d ", root->key);
        inOrder(root->right);
    }
}

// Percurso pre-order da arvore
void preOrder(AVLNode *root) {
    if (root != NULL) {
        printf("%d ", root->key);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// Libera a memoria da arvore
void freeTree(AVLNode *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Busca uma chave na arvore e exibe o caminho percorrido
void searchWithTrace(AVLNode* node, int key) {
    printf("Caminho: ");
    while (node != NULL) {
        printf("%d ", node->key);
        if (key == node->key) {
            printf("\nChave %d encontrada!\n", key);
            return;
        } else if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    printf("\nChave %d NAO encontrada!\n", key);
}

// ============================================
// Impressao da arvore com tabulacao (para visualizacao)
// ============================================
void printTree(AVLNode *root, int level) {
    if(root == NULL)
        return;
    // Imprime subarvore direita primeiro para que a raiz fique no centro
    printTree(root->right, level + 1);
    int i;
    for (i = 0; i < level; i++) {
        printf("\t");
    }
    printf("%d\n", root->key);
    // Imprime subarvore esquerda
    printTree(root->left, level + 1);
}

int main() {
    AVLNode *root = NULL;
    int choice, key;

    while(1) {
        printf("\nMenu de Operacoes:\n");
        printf("1. Inserir chave\n");
        printf("2. Exibir in-order\n");
        printf("3. Exibir pre-order\n");
        printf("4. Remover chave\n");
        printf("5. Buscar com caminho\n"); // Nova opção adicionada
        printf("6. Sair\n");
        printf("7. Imprimir\n");
        do {
	        printf("Escolha uma opcao: ");
    	    scanf("%d", &choice);
		} while( choice < 1 || choice > 7);

        switch(choice) {
            case 1:
                printf("Digite uma chave para inserir: ");
                scanf("%d", &key);
                root = insert(root, key);
                break;
            case 2:
                printf("Exibindo in-order: ");
                inOrder(root);
                printf("\n");
                break;
            case 3:
                printf("Exibindo pre-order: ");
                preOrder(root);
                printf("\n");
                break;
            case 4:
                printf("Digite a chave para remover: ");
                scanf("%d", &key);
                root = deleteNode(root, key);
                break;
            case 5:
                printf("Digite a chave para buscar: ");
                scanf("%d", &key);
                searchWithTrace(root, key);
                break;
            case 6:
                freeTree(root);
                exit(0);
            case 7:
            	printTree(root,0);
            	break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    }

    return 0;
}

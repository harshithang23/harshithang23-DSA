#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int leftThread;
    int rightThread;
} Node;

Node *createNode(int data) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->leftThread = 0;
    node->rightThread = 0;
    return node;
}

void makeThreads(Node *root, Node **previous) {
    if (root == NULL) return;

    makeThreads(root->left, previous);

    if (root->left == NULL) {
        root->left = *previous;
        root->leftThread = 1;
    }

    if (*previous != NULL && (*previous)->right == NULL) {
        (*previous)->right = root;
        (*previous)->rightThread = 1;
    }

    *previous = root;

    makeThreads(root->right, previous);
}

Node *leftmost(Node *node) {
    if (node == NULL) return NULL;

    while (node->leftThread == 0 && node->left != NULL)
        node = node->left;

    return node;
}

void inorderTraversal(Node *root) {
    Node *current = leftmost(root);

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->rightThread)
            current = current->right;
        else
            current = leftmost(current->right);
    }
}

int main(void) {
    Node *root = createNode(20);
    root->left = createNode(10);
    root->right = createNode(30);

    Node *previous = NULL;
    makeThreads(root, &previous);

    printf("Inorder traversal: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}
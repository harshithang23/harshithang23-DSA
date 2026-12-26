#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->data = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node *insert(Node *root, int value) {
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

Node *findMinimum(Node *root) {
    while (root != NULL && root->left != NULL)
        root = root->left;

    return root;
}

Node *deleteNode(Node *root, int value) {
    if (root == NULL)
        return NULL;

    if (value < root->data) {
        root->left = deleteNode(root->left, value);
    } else if (value > root->data) {
        root->right = deleteNode(root->right, value);
    } else {
        if (root->left == NULL) {
            Node *rightChild = root->right;
            free(root);
            return rightChild;
        }

        if (root->right == NULL) {
            Node *leftChild = root->left;
            free(root);
            return leftChild;
        }

        Node *successor = findMinimum(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }

    return root;
}

void inorder(Node *root) {
    if (root == NULL) return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void freeTree(Node *root) {
    if (root == NULL) return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int count = sizeof(values) / sizeof(values[0]);
    int valueToDelete = 30;

    for (int i = 0; i < count; i++)
        root = insert(root, values[i]);

    printf("Before deletion: ");
    inorder(root);

    root = deleteNode(root, valueToDelete);

    printf("\nAfter deleting %d: ", valueToDelete);
    inorder(root);
    printf("\n");

    freeTree(root);
    return 0;
}
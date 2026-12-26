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

void inorder(Node *root) {
    if (root == NULL) return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int search(Node *root, int value) {
    if (root == NULL) return 0;
    if (root->data == value) return 1;

    if (value < root->data)
        return search(root->left, value);

    return search(root->right, value);
}

void freeTree(Node *root) {
    if (root == NULL) return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int count, value, key;

    printf("How many values? ");
    if (scanf("%d", &count) != 1 || count < 0) {
        printf("Invalid count\n");
        return 1;
    }

    printf("Enter the values: ");
    for (int i = 0; i < count; i++) {
        if (scanf("%d", &value) != 1) {
            freeTree(root);
            return 1;
        }
        root = insert(root, value);
    }

    printf("BST in inorder: ");
    inorder(root);
    printf("\nEnter value to search: ");

    if (scanf("%d", &key) != 1) {
        freeTree(root);
        return 1;
    }

    if (search(root, key))
        printf("%d was found in the BST\n", key);
    else
        printf("%d was not found in the BST\n", key);

    freeTree(root);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int npl;
    struct Node *left;
    struct Node *right;
} Node;

int getNpl(Node *node) {
    return node == NULL ? -1 : node->npl;
}

Node *createNode(int key) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->key = key;
    node->npl = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node *merge(Node *first, Node *second) {
    if (first == NULL) return second;
    if (second == NULL) return first;

    if (first->key > second->key) {
        Node *temp = first;
        first = second;
        second = temp;
    }

    first->right = merge(first->right, second);

    if (getNpl(first->left) < getNpl(first->right)) {
        Node *temp = first->left;
        first->left = first->right;
        first->right = temp;
    }

    first->npl = getNpl(first->right) + 1;
    return first;
}

Node *insert(Node *root, int key) {
    return merge(root, createNode(key));
}

Node *deleteMin(Node *root, int *minimum) {
    if (root == NULL)
        return NULL;

    *minimum = root->key;
    Node *newRoot = merge(root->left, root->right);
    free(root);
    return newRoot;
}

void display(Node *root, int depth) {
    if (root == NULL) return;

    display(root->right, depth + 1);

    for (int i = 0; i < depth; i++)
        printf("    ");
    printf("%d (NPL=%d)\n", root->key, root->npl);

    display(root->left, depth + 1);
}

void freeHeap(Node *root) {
    if (root == NULL) return;

    freeHeap(root->left);
    freeHeap(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int count, value;

    printf("How many values? ");
    if (scanf("%d", &count) != 1 || count < 0) {
        printf("Invalid count\n");
        return 1;
    }

    printf("Enter the values: ");
    for (int i = 0; i < count; i++) {
        if (scanf("%d", &value) != 1) {
            freeHeap(root);
            return 1;
        }
        root = insert(root, value);
    }

    printf("\nLeftist heap:\n");
    display(root, 0);

    if (root != NULL) {
        int minimum;
        root = deleteMin(root, &minimum);
        printf("\nDeleted minimum: %d\n", minimum);
        printf("Heap after deletion:\n");
        display(root, 0);
    } else {
        printf("Heap is empty\n");
    }

    freeHeap(root);
    return 0;
}
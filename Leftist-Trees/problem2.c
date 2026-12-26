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

void freeHeap(Node *root) {
    if (root == NULL) return;

    freeHeap(root->left);
    freeHeap(root->right);
    free(root);
}

int main(void) {
    Node *heap1 = NULL;
    Node *heap2 = NULL;
    int count, value;

    printf("How many values in the first heap? ");
    if (scanf("%d", &count) != 1 || count < 0) {
        printf("Invalid count\n");
        return 1;
    }

    printf("Enter the first heap values: ");
    for (int i = 0; i < count; i++) {
        if (scanf("%d", &value) != 1) {
            freeHeap(heap1);
            return 1;
        }
        heap1 = insert(heap1, value);
    }

    printf("How many values in the second heap? ");
    if (scanf("%d", &count) != 1 || count < 0) {
        freeHeap(heap1);
        printf("Invalid count\n");
        return 1;
    }

    printf("Enter the second heap values: ");
    for (int i = 0; i < count; i++) {
        if (scanf("%d", &value) != 1) {
            freeHeap(heap1);
            freeHeap(heap2);
            return 1;
        }
        heap2 = insert(heap2, value);
    }

    Node *mergedHeap = merge(heap1, heap2);

    printf("Values in the merged heap, in ascending order: ");
    while (mergedHeap != NULL) {
        int minimum = mergedHeap->key;
        Node *oldRoot = mergedHeap;
        mergedHeap = merge(mergedHeap->left, mergedHeap->right);
        free(oldRoot);
        printf("%d ", minimum);
    }

    printf("\n");
    return 0;
}
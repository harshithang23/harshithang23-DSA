#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *newNode(int value) {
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

void insertLevelOrder(Node **root, int value) {
    Node *node = newNode(value);

    if (*root == NULL) {
        *root = node;
        return;
    }

    Node *queue[SIZE];
    int front = 0, rear = 0;

    queue[rear++] = *root;

    while (front < rear) {
        Node *current = queue[front++];

        if (current->left == NULL) {
            current->left = node;
            return;
        }
        queue[rear++] = current->left;

        if (current->right == NULL) {
            current->right = node;
            return;
        }
        queue[rear++] = current->right;
    }
}

void levelOrder(Node *root) {
    if (root == NULL) return;

    Node *queue[SIZE];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        Node *current = queue[front++];
        printf("%d ", current->data);

        if (current->left != NULL)
            queue[rear++] = current->left;
        if (current->right != NULL)
            queue[rear++] = current->right;
    }
}

void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int count, value;

    printf("How many nodes? ");
    if (scanf("%d", &count) != 1 || count < 0 || count > SIZE) {
        printf("Invalid number of nodes\n");
        return 1;
    }

    printf("Enter %d values: ", count);
    for (int i = 0; i < count; i++) {
        if (scanf("%d", &value) != 1) {
            freeTree(root);
            return 1;
        }
        insertLevelOrder(&root, value);
    }

    printf("Level-order traversal: ");
    levelOrder(root);
    printf("\n");

    freeTree(root);
    return 0;
}
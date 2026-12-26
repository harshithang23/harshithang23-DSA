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
    node->leftThread = 1;
    node->rightThread = 1;
    return node;
}

Node *insert(Node *root, int data) {
    Node *parent = NULL;
    Node *current = root;

    while (current != NULL) {
        if (data == current->data) {
            printf("Duplicate value ignored: %d\n", data);
            return root;
        }

        parent = current;

        if (data < current->data) {
            if (current->leftThread == 0)
                current = current->left;
            else
                break;
        } else {
            if (current->rightThread == 0)
                current = current->right;
            else
                break;
        }
    }

    Node *newNode = createNode(data);

    if (parent == NULL) {
        root = newNode;
    } else if (data < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->left = newNode;
        parent->leftThread = 0;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->right = newNode;
        parent->rightThread = 0;
    }

    return root;
}

Node *leftmost(Node *node) {
    if (node == NULL) return NULL;

    while (node->leftThread == 0)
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
    Node *root = NULL;
    int values[] = {40, 20, 60, 10, 30, 50, 70};
    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < count; i++)
        root = insert(root, values[i]);

    printf("Inorder traversal: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}
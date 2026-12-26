#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

typedef struct Node {
    int key;
    struct Node *next;
} Node;

int hash(int key) {
    return key % SIZE;
}

void insert(Node *table[], int key) {
    int index = hash(key);

    Node *current = table[index];
    while (current != NULL) {
        if (current->key == key)
            return; // Already present
        current = current->next;
    }

    Node *newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    newNode->key = key;
    newNode->next = table[index];
    table[index] = newNode;
}

int search(Node *table[], int key) {
    int index = hash(key);
    Node *current = table[index];

    while (current != NULL) {
        if (current->key == key)
            return 1;
        current = current->next;
    }

    return 0;
}

void display(Node *table[]) {
    for (int i = 0; i < SIZE; i++) {
        Node *current = table[i];
        printf("%d:", i);

        while (current != NULL) {
            printf(" -> %d", current->key);
            current = current->next;
        }

        printf(" -> NULL\n");
    }
}

void freeTable(Node *table[]) {
    for (int i = 0; i < SIZE; i++) {
        Node *current = table[i];

        while (current != NULL) {
            Node *next = current->next;
            free(current);
            current = next;
        }
    }
}

int main(void) {
    Node *table[SIZE] = {NULL};
    int values[] = {23, 43, 13, 27, 33};
    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < count; i++)
        insert(table, values[i]);

    printf("Hash table (separate chaining):\n");
    display(table);

    int key = 13;
    if (search(table, key))
        printf("%d found in the hash table\n", key);
    else
        printf("%d not found\n", key);

    freeTable(table);
    return 0;
}
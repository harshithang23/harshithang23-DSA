#include <stdio.h>

#define SIZE 10

int hash(int key) {
    return key % SIZE;
}

int insert(int table[], int key) {
    int index = hash(key);

    for (int i = 0; i < SIZE; i++) {
        int slot = (index + i) % SIZE;

        if (table[slot] == -1) {
            table[slot] = key;
            return 1;
        }
        if (table[slot] == key)
            return 1; // Already present
    }

    return 0; // Table is full
}

int search(int table[], int key) {
    int index = hash(key);

    for (int i = 0; i < SIZE; i++) {
        int slot = (index + i) % SIZE;

        if (table[slot] == -1)
            return -1;
        if (table[slot] == key)
            return slot;
    }

    return -1;
}

int main(void) {
    int table[SIZE];
    int values[] = {23, 43, 13, 27, 33};
    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < SIZE; i++)
        table[i] = -1;

    for (int i = 0; i < count; i++) {
        if (!insert(table, values[i]))
            printf("Could not insert %d: table is full\n", values[i]);
    }

    printf("Hash table (linear probing):\n");
    for (int i = 0; i < SIZE; i++) {
        if (table[i] == -1)
            printf("%d: empty\n", i);
        else
            printf("%d: %d\n", i, table[i]);
    }

    int key = 13;
    int position = search(table, key);

    if (position >= 0)
        printf("%d found at index %d\n", key, position);
    else
        printf("%d not found\n", key);

    return 0;
}
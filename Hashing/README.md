# Hashing Programs

This folder contains two C programs demonstrating hashing with different collision-resolution techniques.

- `problem1.c` — Hash table using linear probing
- `problem2.c` — Hash table using separate chaining

The hash function is:

```text
hash(key) = key % 10
```

Therefore, the table size is `10`, and valid indices range from `0` to `9`.

## Program 1: Linear Probing

### Problem Statement

Store integer keys in a fixed-size hash table using the modulo hash function. Resolve collisions by checking the next table slot until an empty slot or duplicate key is found.

### Algorithm

#### Insertion

1. Compute `index = key % SIZE`.
2. Search at `index`, then in successive slots `(index + 1) % SIZE`, `(index + 2) % SIZE`, and so on.
3. Insert the key in the first empty slot.
4. Ignore the key if it is already in the table.
5. If no empty slot is found after checking every slot, report that the table is full.

#### Search

1. Compute `index = key % SIZE`.
2. Start searching at `index`.
3. Continue linearly through the table until:
   - the key is found,
   - an empty slot is encountered,
   - or every slot has been checked.

#### Main Program

1. Initialize every table slot to `-1`.
2. Insert `23`, `43`, `13`, `27`, and `33`.
3. Display the table.
4. Search for `13`.

### Sample Output

```text
Hash table (linear probing):
0: empty
1: empty
2: 23
3: 43
4: 13
5: 27
6: 33
7: empty
8: empty
9: empty
13 found at index 4
```

### Test Cases

| Test case | Input keys / key | Expected behavior |
|---|---|---|
| Normal insertion | `23 43 13 27 33`, search `13` | `13 found at index 4` |
| Missing key | Fixed table, search `99` | `99 not found` |
| Single collision | Insert `2` and `12` | `12` is placed at the next available slot |
| Duplicate key | Insert `23` twice | Duplicate is not inserted again |
| Empty table | Search `23` | `23 not found` |
| Full table | Insert 11 keys into 10 slots | Table-full message is produced |

### Complexity Analysis

Let `n` be the number of stored keys and `m` be the table size.

- **Hash calculation:** $O(1)$.
- **Insertion:**
  - Average and successful search: $O(1)$.
  - Worst case: $O(m)$ when collisions form a cluster or the table is full.
- **Search:**
  - Average case: $O(1)$.
  - Worst case: $O(m)$.
- **Display:** $O(m)$.
- **Time to build the fixed table:** $O(nm)$ in the worst case, although it is usually less.
- **Space:** $O(m)$ for the table.
- **Auxiliary space:** $O(1)$.

## Program 2: Separate Chaining

### Problem Statement

Store integer keys in a hash table using linked lists. When multiple keys hash to the same index, store them in the linked list at that index.

### Algorithm

#### Insertion

1. Compute `index = key % SIZE`.
2. Traverse the linked list at `index`.
3. If the key is already present, do not insert it again.
4. Otherwise, create a new node and insert it at the beginning of the linked list.

#### Search

1. Compute `index = key % SIZE`.
2. Traverse the linked list at that index.
3. Return success if the key is found; otherwise return failure.

#### Display and Cleanup

1. Visit each table index from `0` to `SIZE - 1`.
2. Print its complete linked list.
3. After use, traverse every list and free all dynamically allocated nodes.

### Sample Output

```text
Hash table (separate chaining):
0: -> NULL
1: -> NULL
2: -> NULL
3: -> 33 -> 13 -> 43 -> 23 -> NULL
4: -> NULL
5: -> NULL
6: -> NULL
7: -> 27 -> NULL
8: -> NULL
9: -> NULL
13 found in the hash table
```

The exact list order depends on the inserted keys. In this program, new keys are inserted at the beginning of a chain.

### Test Cases

| Test case | Input keys / key | Expected behavior |
|---|---|---|
| Normal search | `23 43 13 27 33`, search `13` | `13 found in the hash table` |
| Missing key | Fixed table, search `99` | `99 not found` |
| Collision | Insert `3`, `13`, and `23` | All keys appear in index `3` |
| Duplicate key | Insert `23` twice | Duplicate is not inserted again |
| Empty table | Search `23` | `23 not found` |
| Memory cleanup | End of program | Every allocated node is freed |

### Complexity Analysis

Let `n` be the number of stored keys and `m = 10` be the fixed table size.

- **Hash calculation:** $O(1)$.
- **Insertion at a chain:**
  - Average case: $O(1)$ for insertion at the head, but duplicate detection requires a chain search.
  - Worst case: $O(n)$ if all keys occupy one chain.
- **Search:**
  - Average case: $O(n/m)$.
  - Worst case: $O(n)$ when every key hashes to the same index.
- **Display:** $O(n + m)$.
- **Free table:** $O(n + m)$.
- **Space:** $O(n + m)$ for the table and linked-list nodes.
- **Auxiliary space:** $O(1)$, excluding the linked-list nodes.

## Compilation and Execution

```powershell
cd "<workspace>\Hashing"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input Notes

- Both programs currently use fixed test values.
- `problem1.c` uses `-1` to represent an empty slot.
- `problem2.c` allocates memory dynamically and frees it before termination.
- Both implementations ignore duplicate keys.

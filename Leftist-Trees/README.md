# Leftist Tree Programs

This folder contains two C programs for working with a **min leftist heap**.

- `problem1.c` — Insert values, display the heap, and delete the minimum value
- `problem2.c` — Insert values into two heaps, merge them, and extract values in ascending order

## Leftist Tree Properties

- The root contains the minimum key.
- The Null Path Length (NPL) of a node is the length of the shortest path from that node to a `NULL` node.
- `NPL(NULL) = -1`.
- In a leftist heap, `NPL(left) >= NPL(right)`.
- The right path is never longer than $O(\log n)$.

## Program 1: Insert and Delete Minimum

### Problem Statement

Read integer values, insert them into a min leftist heap, display the heap structure and NPL values, delete the minimum node, and display the heap again.

### Algorithm

#### Merge

1. If either heap is `NULL`, return the other heap.
2. Make the heap with the smaller root the new leftist heap root.
3. Recursively merge the original right subtree with the second heap.
4. Attach the merged heap as the new right subtree.
5. If the left child's NPL is less than the right child's NPL, swap the left and right subtrees.
6. Update the node's NPL:

```text
NPL(node) = NPL(right) + 1
```

#### Insert

1. Create a new node with NPL `0`.
2. Merge the existing heap with the new node.

#### Delete Minimum

1. Store the root key as the minimum.
2. Merge the root's left and right subtrees.
3. Free the old root.
4. Return the merged root.

### Sample Input

```text
How many values? 6
Enter the values: 30 10 50 20 40 60
```

### Sample Output

```text
Leftist heap:
        60 (NPL=0)
    50 (NPL=1)
        40 (NPL=0)
10 (NPL=2)
        20 (NPL=0)
    30 (NPL=1)

Deleted minimum: 10
Heap after deletion:
        60 (NPL=0)
    50 (NPL=1)
        40 (NPL=0)
20 (NPL=2)
        30 (NPL=1)
```

The displayed shape may vary based on the merge order, but the heap must retain the minimum at the root and satisfy the leftist property.

### Test Cases

| Test case | Input | Expected result |
|---|---|---|
| Normal values | `30 10 50 20 40 60` | Deletes `10` |
| Empty heap | Count `0` | `Heap is empty` |
| Single value | Count `1`, value `25` | Deletes `25`; resulting heap is empty |
| Ascending values | `10 20 30 40` | Deletes `10` |
| Descending values | `40 30 20 10` | Deletes `10` |
| Duplicate values | `20 10 20 30` | Deletes `10`; duplicate remains |
| Negative values | `-5 -10 0 15` | Deletes `-10` |
| Invalid count | Count `-3` | `Invalid count` |

### Complexity Analysis

Let `n` be the number of nodes and `h` be the height of the heap.

- **Merge:** $O(\log n)$.
- **Insert:** $O(\log n)$ because insertion creates a single-node heap and merges it.
- **Delete minimum:** $O(\log n)$ for merging the left and right subtrees.
- **Display:** $O(n)$.
- **Free heap:** $O(n)$.
- **Recursive merge stack space:** $O(\log n)$.
- **Stored heap space:** $O(n)$.
- **Worst-case auxiliary space:** $O(n)$ if using traversal operations; merge recursion uses $O(\log n)$ stack space.

## Program 2: Merge Two Leftist Heaps

### Problem Statement

Read values for two separate min leftist heaps, merge the heaps using the leftist merge operation, and repeatedly delete the minimum value to print all values in ascending order.

### Algorithm

1. Read the number of values and values for heap 1.
2. Insert each value into heap 1.
3. Read the number of values and values for heap 2.
4. Insert each value into heap 2.
5. Merge heap 1 and heap 2.
6. While the merged heap is not empty:
   - Store the root key.
   - Merge the root's left and right subtrees.
   - Free the old root.
   - Print the stored key.
7. Print no further values when the heap becomes empty.

### Sample Input

```text
How many values in the first heap? 3
Enter the first heap values: 40 20 60
How many values in the second heap? 3
Enter the second heap values: 50 10 30
```

### Sample Output

```text
Values in the merged heap, in ascending order: 10 20 30 40 50 60
```

### Test Cases

| Test case | Heap 1 | Heap 2 | Expected result |
|---|---|---|---|
| Interleaved values | `40 20 60` | `50 10 30` | `10 20 30 40 50 60` |
| Empty first heap | Count `0` | `30 10 20` | `10 20 30` |
| Empty second heap | `40 10 30` | Count `0` | `10 30 40` |
| Both heaps empty | Count `0` | Count `0` | Empty output line |
| Duplicate values | `20 10 30` | `20 10 40` | `10 10 20 20 30 40` |
| Negative values | `-10 5` | `-20 0` | `-20 -10 0 5` |

### Complexity Analysis

Let `n1` be the number of nodes in heap 1 and `n2` be the number of nodes in heap 2. Let `n = n1 + n2`.

- **Building heap 1:** $O(n1 \log n1)$ using repeated insertions.
- **Building heap 2:** $O(n2 \log n2)$ using repeated insertions.
- **Initial heap merge:** $O(\log n)$.
- **Extracting all values:** $O(n \log n)$ because one minimum deletion is performed for each node.
- **Overall time:** $O(n \log n)$.
- **Recursive merge stack:** $O(\log n)$.
- **Stored heap nodes:** $O(n)$.
- **Auxiliary space:** $O(n)$ for the nodes, plus $O(\log n)$ recursion stack during a merge.

## Compilation and Execution

```powershell
cd "<workspace>\Leftist-Trees"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input Notes

- Keys may be positive, zero, or negative integers.
- `problem1.c` reports a heap as empty when no nodes remain.
- `problem2.c` prints the merged heap values in ascending order.
- Both programs dynamically allocate nodes and free heap memory.

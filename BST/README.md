# Binary Search Tree Programs

This folder contains two C programs for working with a Binary Search Tree (BST).

- `problem1.c` — Insert values, perform inorder traversal, and search for a value.
- `problem2.c` — Insert values and delete a node using the inorder successor.

## Common BST Rules

- Nodes in the left subtree contain values smaller than the root.
- Nodes in the right subtree contain values greater than the root.
- Inorder traversal of a BST produces values in ascending order.
- Duplicate values are ignored in `problem1.c`.

## Program 1: BST Insertion, Inorder Traversal, and Search

### Problem Statement

Read a list of integer values, insert each value into a Binary Search Tree, print the inorder traversal, and search for a given key.

### Algorithm

#### Insertion

1. If the root is `NULL`, create and return a new node.
2. If the value is less than the current node's value, insert it in the left subtree.
3. If the value is greater than the current node's value, insert it in the right subtree.
4. Ignore the value if it already exists.

#### Inorder Traversal

1. Traverse the left subtree.
2. Print the current node's value.
3. Traverse the right subtree.

#### Search

1. Return failure if the current node is `NULL`.
2. Return success if the current node contains the key.
3. Search the left subtree if the key is smaller.
4. Search the right subtree if the key is larger.

### Sample Input

```text
How many values? 7
Enter the values: 50 30 70 20 40 60 80
Enter value to search: 40
```

### Sample Output

```text
BST in inorder: 20 30 40 50 60 70 80
Enter value to search: 40 was found in the BST
```

### Test Cases

| Test case | Input | Expected result |
|---|---|---|
| Found key | `50 30 70 20 40 60 80`, search `40` | `40 was found in the BST` |
| Missing key | `50 30 70 20 40 60 80`, search `100` | `100 was not found in the BST` |
| Minimum value | `50 30 70 20 40 60 80`, search `20` | `20 was found in the BST` |
| Maximum value | `50 30 70 20 40 60 80`, search `80` | `80 was found in the BST` |
| Empty tree | Count `0`, search `10` | Inorder output is empty; `10 was not found in the BST` |
| Duplicate values | Values `10 10 20 10`, search `10` | Each duplicate is ignored |
| Invalid count | Count `-2` | `Invalid count` |

### Complexity Analysis

Let `n` be the number of nodes in the BST.

#### Balanced BST

- **Insertion time:** $O(n \log n)$ for inserting `n` values.
- **Search time:** $O(\log n)$.
- **Inorder traversal time:** $O(n)$.

#### Skewed BST

- **Insertion time:** $O(n^2)$ for inserting `n` values in ascending or descending order.
- **Search time:** $O(n)$.
- **Inorder traversal time:** $O(n)$.

#### Space

- **Auxiliary stack space for recursion:** $O(h)$, where `h` is the BST height.
- **Stored tree space:** $O(n)$.
- **Worst-case auxiliary space:** $O(n)$ for a skewed tree.
- **Best-case auxiliary space:** $O(\log n)$ for a balanced tree.

## Program 2: BST Deletion

### Problem Statement

Build a BST from a fixed set of values, delete a given node, and print the inorder traversal before and after deletion.

### Algorithm

1. Insert `50`, `30`, `70`, `20`, `40`, `60`, and `80` into the BST.
2. Print the original inorder traversal.
3. Set the value to be deleted to `30`.
4. If the value is smaller than the current node, search the left subtree.
5. If the value is larger, search the right subtree.
6. When found, handle one of three cases:
   - **No children:** Remove the node and return `NULL`.
   - **One child:** Remove the node and return its child.
   - **Two children:** Replace the node's value with the minimum value in its right subtree, then delete that minimum node.
7. Print the updated inorder traversal.

### Sample Input

This program has fixed values and does not require interactive input.

### Sample Output

```text
Before deletion: 20 30 40 50 60 70 80
After deleting 30: 20 40 50 60 70 80
```

### Test Cases

| Test case | Deleted node | Expected inorder traversal |
|---|---|---|
| Node with no children | `20` | `30 40 50 60 70 80` |
| Node with one child | `70` | `20 30 40 50 60 80` |
| Node with two children | `30` | `20 40 50 60 70 80` |
| Root node | `50` | `20 30 40 60 70 80` |
| Missing value | `100` | Original tree unchanged |
| Only root in a one-node tree | `50` | Empty traversal |

### Complexity Analysis

Let `n` be the number of nodes and `h` be the BST height.

#### Deletion

- **Average case:** $O(h) = O(\log n)$.
- **Worst case:** $O(h) = O(n)$ for a skewed BST.
- **Finding the inorder successor:** $O(h)$.

#### Inorder Traversal

- **Time:** $O(n)$.
- **Recursive stack space:** $O(h)$.

#### Overall Program Space

- **Stored BST:** $O(n)$
- **Recursion stack:** $O(h)$
- **Total auxiliary space:** $O(h)$
- **Worst-case space:** $O(n)$

## Compilation and Execution

```powershell
cd "<workspace>\BST"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input Notes

- `problem1.c` validates the node count and key input.
- `problem1.c` ignores duplicate values.
- `problem2.c` uses fixed values and deletes `30`.

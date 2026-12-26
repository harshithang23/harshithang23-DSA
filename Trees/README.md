# Binary Tree Programs

This folder contains two C programs for creating and traversing binary trees.

- `problem1.c` — Create a binary tree from preorder input and print preorder, inorder, and postorder traversals.
- `problem2.c` — Insert values in level order and print the level-order traversal.

## Program 1: Recursive Tree Traversals

### Problem Statement

Read a binary tree from standard input using preorder notation. Use `-1` to represent an empty child, then print the preorder, inorder, and postorder traversal sequences.

### Algorithm

#### Tree Creation

1. Read an integer value.
2. If the input ends or the value is `-1`, return `NULL`.
3. Allocate a node and store the value.
4. Recursively create the left subtree.
5. Recursively create the right subtree.
6. Return the root node.

#### Preorder Traversal

1. Visit the root.
2. Traverse the left subtree.
3. Traverse the right subtree.

#### Inorder Traversal

1. Traverse the left subtree.
2. Visit the root.
3. Traverse the right subtree.

#### Postorder Traversal

1. Traverse the left subtree.
2. Traverse the right subtree.
3. Visit the root.

### Sample Input

```text
1 2 -1 -1 3 -1 -1
```

This input represents:

```text
    1
   / \
  2   3
```

### Sample Output

```text
Enter values in preorder (-1 for no child):
Preorder: 1 2 3
Inorder: 2 1 3
Postorder: 2 3 1
```

### Test Cases

| Test case | Input | Preorder | Inorder | Postorder |
|---|---|---|---|---|
| Normal tree | `1 2 -1 -1 3 -1 -1` | `1 2 3` | `2 1 3` | `2 3 1` |
| Single node | `10 -1 -1` | `10` | `10` | `10` |
| Empty tree | `-1` | Empty | Empty | Empty |
| Left-skewed tree | `30 20 10 -1 -1 -1 -1` | `30 20 10` | `10 20 30` | `10 20 30` |
| Right-skewed tree | `10 -1 20 -1 30 -1 -1` | `10 20 30` | `10 20 30` | `30 20 10` |
| Negative values | `-5 -10 -1 -1 0 -1 -1` | `-5 -10 0` | `-10 -5 0` | `-10 0 -5` |

### Complexity Analysis

Let `n` be the number of nodes and `h` be the tree height.

- **Tree creation:** $O(n)$.
- **Preorder traversal:** $O(n)$.
- **Inorder traversal:** $O(n)$.
- **Postorder traversal:** $O(n)$.
- **Memory for stored nodes:** $O(n)$.
- **Recursion stack:** $O(h)$.
- **Worst-case stack space:** $O(n)$ for a skewed tree.
- **Best-case stack space:** $O(\log n)$ for a balanced tree.

## Program 2: Level-Order Insertion and Traversal

### Problem Statement

Read `n` integer values, insert each value into the first available position in a binary tree, and print the level-order traversal.

The tree is completed level by level:

- The first value becomes the root.
- The second value becomes the left child.
- The third value becomes the right child.
- Later values fill the next available child positions.

### Algorithm

#### Inserting a Node in Level Order

1. Create a new node.
2. If the tree is empty, make the new node the root.
3. Otherwise, initialize a queue containing the root.
4. Remove nodes from the queue one by one.
5. If the current node has no left child, attach the new node to the left and stop.
6. Otherwise, enqueue the left child.
7. If the current node has no right child, attach the new node to the right and stop.
8. Otherwise, enqueue the right child.

#### Level-Order Traversal

1. If the tree is empty, return.
2. Enqueue the root.
3. Remove a node from the front of the queue.
4. Print the node's value.
5. Enqueue the left child if it exists.
6. Enqueue the right child if it exists.
7. Repeat until the queue is empty.

### Sample Input

```text
How many nodes? 5
Enter 5 values: 1 2 3 4 5
```

### Sample Output

```text
Level-order traversal: 1 2 3 4 5
```

### Test Cases

| Test case | Input | Expected traversal |
|---|---|---|
| Five nodes | `1 2 3 4 5` | `1 2 3 4 5` |
| Single node | `10` | `10` |
| Empty tree | Count `0` | `Level-order traversal:` |
| Negative values | `-5 -2 -8 -1 -3` | `-5 -2 -8 -1 -3` |
| Duplicate values | `7 7 7 7` | `7 7 7 7` |
| Invalid negative count | Count `-2` | `Invalid number of nodes` |
| Too many nodes | Count `101` | `Invalid number of nodes` |

### Complexity Analysis

Let `n` be the number of nodes.

#### Level-Order Insertion

- A queue is used to find the first available parent position.
- A single insertion takes $O(n)$ in the worst case because it may traverse many nodes.
- Inserting `n` values takes $O(n^2)$ in the worst case.

#### Level-Order Traversal

- **Time:** $O(n)$.
- Each node is inserted into and removed from the queue once.

#### Storage

- **Stored binary tree:** $O(n)$.
- **Queue used during insertion/traversal:** $O(n)$ in the worst case.
- **Fixed queue capacity:** `SIZE = 100`.
- **Auxiliary stack during freeing:** $O(h)$, where `h` is the tree height.

## Compilation and Execution

```powershell
cd "<workspace>\Trees"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input Notes

- In `problem1.c`, `-1` marks an empty child.
- In `problem2.c`, the maximum node count is `100` because `SIZE` is `100`.
- `problem2.c` fills nodes by level order and does not maintain BST ordering.

# Threaded Binary Tree Programs

This folder contains two C programs for implementing and traversing threaded binary trees.

- `problem1.c` — Convert an existing binary tree into an inorder threaded binary tree.
- `problem2.c` — Insert values into an inorder threaded binary search tree and traverse it.

Thread flags indicate whether a child pointer is a real child or a thread:

- `leftThread = 1`: `left` is an inorder predecessor thread.
- `rightThread = 1`: `right` is an inorder successor thread.
- A flag value of `0` means that pointer refers to an actual child node.

## Program 1: Inorder Threaded Binary Tree

### Problem Statement

Create a binary tree containing the values `20`, `10`, and `30`, convert it into an inorder threaded binary tree, and perform inorder traversal without recursion or an explicit stack.

### Algorithm

1. Create the binary tree:

```text
      20
     /  \
   10    30
```

2. Use a recursive inorder traversal to process each node.
3. Keep track of the previously visited node.
4. If a node's left pointer is `NULL`, replace it with a thread pointing to the previous inorder node.
5. If the previous node's right pointer is `NULL`, replace it with a thread pointing to the current node.
6. Find the leftmost node of the threaded tree.
7. Print the current node.
8. If the current node has a right thread, follow it.
9. Otherwise, find the leftmost node in the right subtree.
10. Repeat until the traversal reaches `NULL`.

### Sample Output

```text
Inorder traversal: 10 20 30
```

### Test Cases

| Test case | Tree structure | Expected inorder traversal |
|---|---|---|
| Three-node tree | Root `20`, left `10`, right `30` | `10 20 30` |
| Single node | Root only | `Root value` |
| Left-skewed tree | `30`, left `20`, left `10` | Ascending node order |
| Right-skewed tree | `10`, right `20`, right `30` | Ascending node order |
| Empty tree | Root `NULL` | No nodes printed |

### Complexity Analysis

Let `n` be the number of nodes and `h` be the tree height.

- **Thread creation:** $O(n)$.
- **Inorder traversal:** $O(n)$.
- **Finding the leftmost node:** $O(h)$ for one call.
- **Recursive thread creation stack:** $O(h)$.
- **Stored tree:** $O(n)$.
- **Auxiliary stack space:** $O(h)$ during thread creation.
- **Worst-case auxiliary space:** $O(n)$ for a skewed tree.

## Program 2: Inorder Threaded Binary Search Tree

### Problem Statement

Insert the values `40`, `20`, `60`, `10`, `30`, `50`, and `70` into an inorder threaded binary search tree. Ignore duplicate values and print the inorder traversal using the threads.

### Algorithm

#### Insertion

1. Start with `root = NULL`.
2. Search for the insertion position using BST rules.
3. During the search:
   - Move left if the value is less than the current node and `leftThread == 0`.
   - Move right if the value is greater than the current node and `rightThread == 0`.
   - Stop if a thread is encountered.
4. If the key already exists, ignore it.
5. Create a new node initially containing thread flags set to `1`.
6. If inserting as the left child:
   - Copy the parent's left thread into the new node's left pointer.
   - Point the new node's right pointer to the parent.
   - Replace the parent's left child pointer with the new node.
   - Set `parent->leftThread = 0`.
7. If inserting as the right child:
   - Point the new node's left pointer to the parent.
   - Copy the parent's right thread into the new node's right pointer.
   - Replace the parent's right child pointer with the new node.
   - Set `parent->rightThread = 0`.

#### Inorder Traversal

1. Find the leftmost node in the tree.
2. Print the current node.
3. If `rightThread` is `1`, follow `right` to the inorder successor.
4. Otherwise, move to the right child and then find its leftmost node.
5. Repeat until the traversal reaches `NULL`.

### Sample Output

```text
Inorder traversal: 10 20 30 40 50 60 70
```

For duplicate input, the program can print:

```text
Duplicate value ignored: 40
```

### Test Cases

| Test case | Input values | Expected result |
|---|---|---|
| Normal BST | `40 20 60 10 30 50 70` | `10 20 30 40 50 60 70` |
| Minimum-first insertion | `10 20 30 40 50` | `10 20 30 40 50` |
| Maximum-first insertion | `50 40 30 20 10` | `10 20 30 40 50` |
| Duplicate key | Insert `40` twice | Duplicate ignored |
| Single node | `40` | `40` |
| Empty tree | No values inserted | No nodes printed |
| Negative keys | `-10 -30 -20 0` | `-30 -20 -10 0` |

### Complexity Analysis

Let `n` be the number of nodes and `h` be the BST height.

#### Insertion

- **Average case:** $O(\log n)$.
- **Worst case:** $O(n)$ for a skewed threaded binary search tree.
- **Duplicate search:** $O(h)$ in the worst case.

#### Inorder Traversal

- **Time:** $O(n)$.
- **Auxiliary space:** $O(1)$ because the traversal follows threads directly and does not use recursion or a stack.

#### Storage

- **Tree storage:** $O(n)$.
- **Thread traversal auxiliary space:** $O(1)$.
- **Overall program space:** $O(n)$ for the nodes.

## Compilation and Execution

```powershell
cd "<workspace>\Threaded-Binary-Trees"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input and Implementation Notes

- `problem1.c` creates a fixed tree containing `20`, `10`, and `30`.
- `problem2.c` inserts fixed values and does not use interactive input.
- Threaded traversal avoids recursion and an explicit stack.
- The programs should free dynamically allocated nodes when long-running or expanded versions are used.

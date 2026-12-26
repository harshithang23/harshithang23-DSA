# Stack and Queue Programs

This folder contains two C programs demonstrating basic linear data structures implemented using arrays.

- `problem1.c` — Stack operations
- `problem2.c` — Queue operations

## Program 1: Stack Using an Array

### Problem Statement

Implement a stack of fixed capacity `10` using an integer array. Perform push operations for `10`, `20`, and `30`, display the stack, pop the top element, and display the stack again.

A stack follows the **Last-In First-Out (LIFO)** principle.

### Algorithm

#### Push

1. Check whether `top == SIZE - 1`.
2. If it is, print `Stack Overflow`.
3. Otherwise, increment `top` and store the value at `stack[top]`.

#### Pop

1. Check whether `top == -1`.
2. If it is, print `Stack Underflow`.
3. Otherwise, print `stack[top]` and decrement `top`.

#### Display

1. If `top == -1`, print `Stack is empty`.
2. Otherwise, print all elements from `top` down to `0`.

### Sample Output

```text
Stack: 30 20 10
Popped: 30
Stack: 20 10
```

### Test Cases

| Test case | Operations | Expected behavior |
|---|---|---|
| Normal push and pop | Push `10`, `20`, `30`; pop | Display `30 20 10`; pop `30` |
| Empty stack pop | Pop when `top == -1` | `Stack Underflow` |
| Empty stack display | Display when `top == -1` | `Stack is empty` |
| Stack overflow | Push 11 values into 10 slots | Final push prints `Stack Overflow` |
| Pop all elements | Pop from a stack containing `10 20 30` | Pop `30`, `20`, and `10`, ending empty |
| Push after popping | Pop an element and push a new element | New element becomes the top element |

### Complexity Analysis

Let `n` be the number of elements currently in the stack.

- **Push:** $O(1)$.
- **Pop:** $O(1)$.
- **Display:** $O(n)$.
- **Array storage:** $O(SIZE)$, where `SIZE = 10`.
- **Auxiliary space:** $O(1)$ for each operation.
- **Overall program space:** $O(SIZE)$.

## Program 2: Queue Using an Array

### Problem Statement

Implement a linear queue of fixed capacity `10` using an integer array. Perform enqueue operations for `10`, `20`, and `30`, display the queue, dequeue the front element, and display the queue again.

A queue follows the **First-In First-Out (FIFO)** principle.

### Algorithm

#### Enqueue

1. Check whether `rear == SIZE - 1`.
2. If it is, print `Queue Overflow`.
3. Otherwise, if `front == -1`, set `front = 0`.
4. Increment `rear` and store the value at `queue[rear]`.

#### Dequeue

1. Check whether `front == -1` or `front > rear`.
2. If it is, print `Queue Underflow`.
3. Otherwise, print `queue[front]` and increment `front`.

#### Display

1. If `front == -1` or `front > rear`, print `Queue is empty`.
2. Otherwise, print elements from `front` through `rear`.

### Sample Output

```text
Queue: 10 20 30
Removed: 10
Queue: 20 30
```

### Test Cases

| Test case | Operations | Expected behavior |
|---|---|---|
| Normal enqueue and dequeue | Enqueue `10`, `20`, `30`; dequeue | Display `10 20 30`; remove `10` |
| Empty queue dequeue | Dequeue initially empty queue | `Queue Underflow` |
| Empty queue display | Display initially empty queue | `Queue is empty` |
| Queue overflow | Enqueue 11 values | Final enqueue prints `Queue Overflow` |
| Dequeue all elements | Dequeue `10`, `20`, `30` | Removes in FIFO order |
| Dequeue then enqueue | Dequeue and then enqueue another value | Existing linear queue implementation does not reuse earlier positions |

### Complexity Analysis

Let `n` be the number of elements currently in the queue.

- **Enqueue:** $O(1)$.
- **Dequeue:** $O(1)$.
- **Display:** $O(n)$.
- **Array storage:** $O(SIZE)$, where `SIZE = 10`.
- **Auxiliary space:** $O(1)$ for each operation.
- **Overall program space:** $O(SIZE)$.

## Compilation and Execution

```powershell
cd "<workspace>\Stack-Queue"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input and Implementation Notes

- Both programs use fixed-size arrays.
- The stack is displayed from top to bottom.
- The queue is displayed from front to rear.
- The queue implementation in `problem2.c` is linear, not circular.
- The program values are fixed and do not accept interactive input.

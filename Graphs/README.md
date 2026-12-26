# Graph Traversal Programs

This folder contains two C programs for traversing an **undirected graph** represented using an adjacency matrix:

- `problem1.c` — Breadth-First Search (BFS)
- `problem2.c` — Depth-First Search (DFS)

The vertices are numbered from `0` to `n - 1`.

## Program 1: Breadth-First Search

### Problem Statement

Read the number of vertices and undirected edges, store the graph in an adjacency matrix, and print all vertices reachable from a given starting vertex using Breadth-First Search.

### Algorithm

1. Read `n` vertices and `edges`.
2. Initialize an `n x n` adjacency matrix and a visited array.
3. Read each edge `(u, v)` and set both `graph[u][v]` and `graph[v][u]` to `1`.
4. Read the starting vertex.
5. Mark the starting vertex as visited and insert it into a queue.
6. Repeatedly remove a vertex from the queue and print it.
7. Visit every unvisited neighbor of the removed vertex in ascending vertex order.

### Sample Input

```text
5 4
0 1
0 2
1 3
1 4
0
```

### Sample Output

```text
Enter number of vertices and edges: Enter each edge (vertex1 vertex2):
Enter starting vertex: BFS traversal: 0 1 2 3 4
```

### Test Cases

| Test case | Input | Expected result |
|---|---|---|
| Normal connected graph | `5 4`, edges `0-1`, `0-2`, `1-3`, `1-4`, start `0` | `0 1 2 3 4` |
| Disconnected graph | `5 3`, edges `0-1`, `1-2`, `3-4`, start `0` | `0 1 2` |
| Single vertex | `1 0`, start `0` | `0` |
| Invalid vertex | `3 2`, valid edges followed by start `5` | `Invalid starting vertex` |
| Invalid edge | `3 1`, edge `0 4` | `Invalid edge` |

### Complexity Analysis

- **Time complexity:** $O(V^2)$ because, for every visited vertex, the algorithm scans all `V` columns of the adjacency matrix.
- **Space complexity:** $O(V^2)$ for the adjacency matrix, plus $O(V)$ for the queue and visited array. The total auxiliary space is $O(V^2)$.

## Program 2: Depth-First Search

### Problem Statement

Read an undirected graph using an adjacency matrix and print all vertices reachable from a given starting vertex using recursive Depth-First Search.

### Algorithm

1. Read `n` vertices and `edges`.
2. Initialize the adjacency matrix and visited array.
3. Read each edge `(u, v)` and set both `graph[u][v]` and `graph[v][u]` to `1`.
4. Read the starting vertex.
5. Call `dfs(startingVertex)`:
   - Mark the current vertex as visited.
   - Print the current vertex.
   - Recursively visit each unvisited neighbor in ascending vertex order.

### Sample Input

```text
5 4
0 1
0 2
1 3
1 4
0
```

### Sample Output

```text
Enter number of vertices and edges: Enter each edge (vertex1 vertex2):
Enter starting vertex: DFS traversal: 0 1 3 4 2
```

### Test Cases

| Test case | Input | Expected result |
|---|---|---|
| Normal connected graph | `5 4`, edges `0-1`, `0-2`, `1-3`, `1-4`, start `0` | `0 1 3 4 2` |
| Disconnected graph | `5 3`, edges `0-1`, `1-2`, `3-4`, start `3` | `3 4` |
| Single vertex | `1 0`, start `0` | `0` |
| Invalid vertex | `3 2`, valid edges followed by start `-1` | `Invalid starting vertex` |
| Invalid edge | `3 1`, edge `2 5` | `Invalid edge` |

### Complexity Analysis

- **Time complexity:** $O(V^2)$ because DFS examines all `V` neighbors of every visited vertex in the adjacency-matrix representation.
- **Space complexity:** $O(V^2)$ for the adjacency matrix and $O(V)$ for the visited array. Recursive calls use $O(V)$ stack space in the worst case. The total space is $O(V^2)$.

## Compilation and Execution

```powershell
cd "<workspace>\Graphs"

gcc problem1.c -o problem1.exe
.\problem1.exe

gcc problem2.c -o problem2.exe
.\problem2.exe
```

## Input Notes

- Both programs support an undirected graph only.
- Valid vertex numbers are `0` through `n - 1`.
- The traversal output includes only the vertices reachable from the selected starting vertex.
- Neighbor order is ascending because both programs scan vertex numbers from `0` to `n - 1`.

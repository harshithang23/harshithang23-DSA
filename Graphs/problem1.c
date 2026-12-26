#include <stdio.h>

#define MAX 100

int main(void) {
    int graph[MAX][MAX] = {0};
    int visited[MAX] = {0};
    int queue[MAX];
    int n, edges, source;
    int front = 0, rear = 0;

    printf("Enter number of vertices and edges: ");
    if (scanf("%d %d", &n, &edges) != 2 || n < 1 || n > MAX ||
        edges < 0 || edges > n * (n - 1) / 2) {
        printf("Invalid graph size\n");
        return 1;
    }

    printf("Enter each edge (vertex1 vertex2):\n");
    for (int i = 0; i < edges; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2 ||
            u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge\n");
            return 1;
        }
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Enter starting vertex: ");
    if (scanf("%d", &source) != 1 || source < 0 || source >= n) {
        printf("Invalid starting vertex\n");
        return 1;
    }

    visited[source] = 1;
    queue[rear++] = source;

    printf("BFS traversal: ");
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (int neighbor = 0; neighbor < n; neighbor++) {
            if (graph[current][neighbor] && !visited[neighbor]) {
                visited[neighbor] = 1;
                queue[rear++] = neighbor;
            }
        }
    }

    printf("\n");
    return 0;
}
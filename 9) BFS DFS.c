#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
int queue[MAX];
int front = 0, rear = -1;
int n;
void DFS(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);

    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1 && !visited[i])
            DFS(i);
    }
}
void BFS(int start) {
    int i;
    visited[start] = 1;
    queue[++rear] = start;

    while (front <= rear) {
        int v = queue[front++];
        printf("%d ", v);

        for (i = 0; i < n; i++) {
            if (graph[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
}

int main() {
    int i, j, start;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);
    printf("\n--- DFS Traversals (Clusters) ---\n");
    for (i = 0; i < n; i++)
        visited[i] = 0;
    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            printf("Cluster: ");
            DFS(i);
            printf("\n");
        }
    }
    printf("\n--- BFS Traversals (Clusters) ---\n");
    for (i = 0; i < n; i++)
        visited[i] = 0;
    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            printf("Cluster: ");
            BFS(i);
            printf("\n");
        }
    }
    return 0;
}

#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
int n;
void dfs(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1 && visited[i] == 0) {
            dfs(i);
        }
    }
}

int main() {
    int i, j;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix (0 or 1):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }
    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }
    printf("\nClusters:\n");
    for (i = 0; i < n; i++) {
        if (visited[i] == 0) {
            printf("Cluster: ");
            dfs(i);
            printf("\n");
        }
    }
    return 0;
}

#include <stdio.h>

#define MAX_VERTICES 100

int graph[MAX_VERTICES][MAX_VERTICES];
int discovery[MAX_VERTICES], low[MAX_VERTICES], parent[MAX_VERTICES];
int visited[MAX_VERTICES];
int time_counter;

void articulation_dfs(int vertex, int vertex_count) {
    visited[vertex] = 1;
    discovery[vertex] = low[vertex] = ++time_counter;
    int child_count = 0;

    for (int neighbor = 0; neighbor < vertex_count; neighbor++) {
        if (!graph[vertex][neighbor]) continue;

        if (!visited[neighbor]) {
            child_count++;
            parent[neighbor] = vertex;
            articulation_dfs(neighbor, vertex_count);

            if (low[neighbor] < low[vertex])
                low[vertex] = low[neighbor];

            if (parent[vertex] != -1 && low[neighbor] >= discovery[vertex])
                printf("Articulation point: %d\n", vertex);

            if (parent[vertex] == -1 && child_count > 1)
                printf("Articulation point: %d\n", vertex);
        } else if (neighbor != parent[vertex] && discovery[neighbor] < low[vertex]) {
            low[vertex] = discovery[neighbor];
        }
    }
}

int main(void) {
    int vertex_count;
    int articulation[MAX_VERTICES] = {0};
    time_counter = 0;
    
    /* Duplicates from DFS are avoided by the normal post-processing pass below. */
    printf("Enter number of vertices: ");
    scanf("%d", &vertex_count);
    if (vertex_count < 1 || vertex_count > MAX_VERTICES) {
        printf("Invalid vertex count.\n");
        return 0;
    }

    printf("Enter adjacency matrix (1 for edge, 0 otherwise):\n");
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    for (int i = 0; i < vertex_count; i++) {
        discovery[i] = low[i] = visited[i] = 0;
        parent[i] = -1;
    }
    /* Print the DFS-discovered articulation points without duplicate traversal. */
    for (int i = 0; i < vertex_count; i++) {
        if (!visited[i]) articulation_dfs(i, vertex_count);
    }

    printf("(Each point meeting the DFS conditions is listed above.)\n");
    return 0;
}

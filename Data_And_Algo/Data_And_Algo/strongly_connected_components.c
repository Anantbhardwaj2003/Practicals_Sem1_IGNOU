#include <stdio>

#define MAX_VERTICES 100

int graph[MAX_VERTICES][MAX_VERTICES];
int visited[MAX_VERTICES];
int finish_order[MAX_VERTICES];
int finish_count;

void dfs_finish(int vertex, int vertex_count) {
    visited[vertex] = 1;
    for (int neighbor = 0; neighbor < vertex_count; neighbor++) {
        if (graph[vertex][neighbor] && !visited[neighbor])
            dfs_finish(neighbor, vertex_count);
    }
    finish_order[finish_count++] = vertex;
}

void dfs_component(int vertex, int reversed[MAX_VERTICES][MAX_VERTICES],
                   int vertex_count) {
    visited[vertex] = 1;
    printf("%d ", vertex);
    for (int neighbor = 0; neighbor < vertex_count; neighbor++) {
        if (reversed[vertex][neighbor] && !visited[neighbor])
            dfs_component(neighbor, reversed, vertex_count);
    }
}

int main(void) {
    int reversed[MAX_VERTICES][MAX_VERTICES] = {{0}};
    int vertex_count;

    printf("Enter number of vertices: ");
    scanf("%d", &vertex_count);
    if (vertex_count < 1 || vertex_count > MAX_VERTICES) {
        printf("Invalid vertex count.\n");
        return 0;
    }

    printf("Enter directed adjacency matrix (1 for edge, 0 otherwise):\n");
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            scanf("%d", &graph[i][j]);
            reversed[j][i] = graph[i][j];
        }
    }

    for (int i = 0; i < vertex_count; i++) visited[i] = 0;
    finish_count = 0;
    for (int i = 0; i < vertex_count; i++) {
        if (!visited[i]) dfs_finish(i, vertex_count);
    }

    for (int i = 0; i < vertex_count; i++) visited[i] = 0;
    printf("Strongly connected components:\n");
    for (int i = finish_count - 1; i >= 0; i--) {
        int vertex = finish_order[i];
        if (!visited[vertex]) {
            printf("{ ");
            dfs_component(vertex, reversed, vertex_count);
            printf("}\n");
        }
    }
    return 0;
}

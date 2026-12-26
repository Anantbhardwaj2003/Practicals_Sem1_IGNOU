#include <stdio.h>

#define MAX_VERTICES 100

int graph[MAX_VERTICES][MAX_VERTICES];
int in_degree[MAX_VERTICES];
int visited[MAX_VERTICES];

int main(void) {
    int vertex_count, edge_count;
    printf("Enter number of vertices: ");
    scanf("%d", &vertex_count);
    printf("Enter number of directed edges: ");
    scanf("%d", &edge_count);

    if (vertex_count < 1 || vertex_count > MAX_VERTICES) {
        printf("Invalid vertex count.\n");
        return 0;
    }

    for (int i = 0; i < vertex_count; i++) {
        in_degree[i] = 0;
        visited[i] = 0;
        for (int j = 0; j < vertex_count; j++) graph[i][j] = 0;
    }

    for (int i = 0; i < edge_count; i++) {
        int source, destination;
        printf("Edge %d (source destination): ", i + 1);
        scanf("%d %d", &source, &destination);
        if (source < 0 || source >= vertex_count ||
            destination < 0 || destination >= vertex_count) {
            printf("Invalid edge.\n");
            i--;
            continue;
        }
        if (!graph[source][destination]) {
            graph[source][destination] = 1;
            in_degree[destination]++;
        }
    }

    printf("Topological order: ");
    for (int step = 0; step < vertex_count; step++) {
        int selected = -1;
        for (int i = 0; i < vertex_count; i++) {
            if (!visited[i] && in_degree[i] == 0) {
                selected = i;
                break;
            }
        }

        if (selected == -1) {
            printf("\nGraph contains a cycle; topological order is not possible.\n");
            return 0;
        }

        visited[selected] = 1;
        printf("%d ", selected);
        for (int destination = 0; destination < vertex_count; destination++) {
            if (graph[selected][destination])
                in_degree[destination]--;
        }
    }
    printf("\n");
    return 0;
}

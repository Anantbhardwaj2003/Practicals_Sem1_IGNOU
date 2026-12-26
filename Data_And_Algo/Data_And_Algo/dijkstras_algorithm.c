#include <stdio.h>
#include <limits.h>

#define MAX_VERTICES 100

int main(void) {
    int graph[MAX_VERTICES][MAX_VERTICES];
    int vertex_count, source;
    int distance[MAX_VERTICES], visited[MAX_VERTICES];

    printf("Enter number of vertices: ");
    scanf("%d", &vertex_count);
    if (vertex_count < 1 || vertex_count > MAX_VERTICES) {
        printf("Invalid vertex count.\n");
        return 0;
    }

    printf("Enter adjacency matrix (0 for no edge, non-zero for weight):\n");
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            scanf("%d", &graph[i][j]);
        }
    }
    printf("Enter source vertex (0 to %d): ", vertex_count - 1);
    scanf("%d", &source);
    if (source < 0 || source >= vertex_count) {
        printf("Invalid source.\n");
        return 0;
    }

    for (int i = 0; i < vertex_count; i++) {
        distance[i] = INT_MAX;
        visited[i] = 0;
    }
    distance[source] = 0;

    for (int iteration = 0; iteration < vertex_count - 1; iteration++) {
        int minimum = INT_MAX, selected = -1;
        for (int i = 0; i < vertex_count; i++) {
            if (!visited[i] && distance[i] < minimum) {
                minimum = distance[i];
                selected = i;
            }
        }
        if (selected == -1) break;
        visited[selected] = 1;

        for (int i = 0; i < vertex_count; i++) {
            if (!visited[i] && graph[selected][i] > 0 &&
                distance[selected] != INT_MAX &&
                distance[selected] + graph[selected][i] < distance[i]) {
                distance[i] = distance[selected] + graph[selected][i];
            }
        }
    }

    printf("Vertex\tShortest distance\n");
    for (int i = 0; i < vertex_count; i++) {
        printf("%d\t", i);
        if (distance[i] == INT_MAX) printf("INF\n");
        else printf("%d\n", distance[i]);
    }
    return 0;
}

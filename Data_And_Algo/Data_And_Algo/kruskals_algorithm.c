#include <stdio>
#include <stdlib>

#define MAX_EDGES 1000

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

int compare_edges(const void *a, const void *b) {
    const Edge *edge_a = a;
    const Edge *edge_b = b;
    return edge_a->weight - edge_b->weight;
}

int find_set(int parent[], int vertex) {
    if (parent[vertex] != vertex)
        parent[vertex] = find_set(parent, vertex);
    return parent[vertex];
}

void union_sets(int parent[], int rank[], int first, int second) {
    first = find_set(parent, first);
    second = find_set(parent, second);
    if (first == second) return;

    if (rank[first] < rank[second]) parent[first] = second;
    else if (rank[first] > rank[second]) parent[second] = first;
    else {
        parent[second] = first;
        rank[first]++;
    }
}

int main(void) {
    Edge edges[MAX_EDGES];
    int vertex_count, edge_count;
    int parent[MAX_EDGES], rank[MAX_EDGES] = {0};

    printf("Enter number of vertices: ");
    scanf("%d", &vertex_count);
    printf("Enter number of edges: ");
    scanf("%d", &edge_count);
    if (vertex_count < 1 || edge_count < 0 || edge_count > MAX_EDGES) {
        printf("Invalid graph size.\n");
        return 0;
    }

    for (int i = 0; i < edge_count; i++) {
        printf("Edge %d (source destination weight): ", i + 1);
        scanf("%d %d %d",
              &edges[i].source,
              &edges[i].destination,
              &edges[i].weight);
    }

    for (int i = 0; i < vertex_count; i++) parent[i] = i;
    qsort(edges, (size_t)edge_count, sizeof(Edge), compare_edges);

    int selected_count = 0, total_weight = 0;
    printf("Minimum spanning tree edges:\n");
    for (int i = 0; i < edge_count && selected_count < vertex_count - 1; i++) {
        int source_root = find_set(parent, edges[i].source);
        int destination_root = find_set(parent, edges[i].destination);
        if (source_root != destination_root) {
            printf("%d -- %d (weight %d)\n",
                   edges[i].source,
                   edges[i].destination,
                   edges[i].weight);
            total_weight += edges[i].weight;
            selected_count++;
            union_sets(parent, rank, source_root, destination_root);
        }
    }

    if (selected_count != vertex_count - 1)
        printf("The graph is disconnected; no spanning tree.\n");
    else
        printf("Total weight: %d\n", total_weight);
    return 0;
}

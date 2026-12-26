#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *build_level_order(int values[], int count, int index) {
    if (index >= count || values[index] == -1) return NULL;
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = values[index];
    node->left = build_level_order(values, count, 2 * index + 1);
    node->right = build_level_order(values, count, 2 * index + 2);
    return node;
}

int identical(Node *first, Node *second) {
    if (!first && !second) return 1;
    if (!first || !second) return 0;
    return first->data == second->data &&
           identical(first->left, second->left) &&
           identical(first->right, second->right);
}

void read_tree(const char *name, int values[], int *count) {
    printf("Enter number of level-order positions for tree %s (-1 for empty): ",
           name);
    scanf("%d", count);
    if (*count < 1 || *count > SIZE) {
        printf("Invalid count.\n");
        *count = 0;
        return;
    }
    for (int i = 0; i < *count; i++) {
        printf("%s position %d: ", name, i + 1);
        scanf("%d", &values[i]);
    }
}

int main(void) {
    int first_values[SIZE], second_values[SIZE];
    int first_count = 0, second_count = 0;

    read_tree("A", first_values, &first_count);
    read_tree("B", second_values, &second_count);
    if (!first_count || !second_count) return 0;

    Node *first = build_level_order(first_values, first_count, 0);
    Node *second = build_level_order(second_values, second_count, 0);

    if (identical(first, second))
        printf("Both binary trees are the same.\n");
    else
        printf("Both binary trees are different.\n");

    return 0;
}

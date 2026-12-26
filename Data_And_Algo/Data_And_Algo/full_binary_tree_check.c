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

int is_full(Node *root) {
    if (!root) return 1;
    if (!root->left && !root->right) return 1;
    if (root->left && root->right)
        return is_full(root->left) && is_full(root->right);
    return 0;
}

int main(void) {
    int values[SIZE], count;
    printf("Enter number of level-order positions (-1 for empty): ");
    scanf("%d", &count);
    if (count < 1 || count > SIZE) {
        printf("Invalid count.\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        printf("Position %d: ", i + 1);
        scanf("%d", &values[i]);
    }

    Node *root = build_level_order(values, count, 0);
    printf(is_full(root) ? "The binary tree is full.\n"
                         : "The binary tree is not full.\n");
    return 0;
}

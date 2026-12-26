#include <stdio.h>
#include <stdlib.h>

typedef struct GeneralNode {
    int data;
    int child_count;
    struct GeneralNode **children;
} GeneralNode;

typedef struct BinaryNode {
    int data;
    struct BinaryNode *left;
    struct BinaryNode *right;
} BinaryNode;

GeneralNode *read_general_tree(int *counter) {
    int value, child_count;
    printf("Enter node value (-1 for no node): ");
    scanf("%d", &value);
    if (value == -1) return NULL;

    printf("Enter number of children for %d: ", value);
    scanf("%d", &child_count);

    GeneralNode *node = (GeneralNode *)malloc(sizeof(GeneralNode));
    node->data = value;
    node->child_count = child_count;
    node->children = child_count > 0
        ? (GeneralNode **)calloc((size_t)child_count, sizeof(GeneralNode *))
        : NULL;
    (*counter)++;
    for (int i = 0; i < child_count; i++) {
        printf("Child %d of %d:\n", i + 1, value);
        node->children[i] = read_general_tree(counter);
    }
    return node;
}

BinaryNode *convert(GeneralNode *node) {
    if (!node) return NULL;
    BinaryNode *binary = (BinaryNode *)malloc(sizeof(BinaryNode));
    binary->data = node->data;
    binary->left = NULL;
    binary->right = NULL;

    BinaryNode *sibling_tail = NULL;
    for (int i = 0; i < node->child_count; i++) {
        BinaryNode *child = convert(node->children[i]);
        if (!child) continue;
        if (!binary->left) binary->left = child;
        else sibling_tail->right = child;
        sibling_tail = child;
        while (sibling_tail->right) sibling_tail = sibling_tail->right;
    }
    return binary;
}

void print_binary(BinaryNode *root, int level) {
    if (!root) return;
    for (int i = 0; i < level; i++) printf("  ");
    printf("%d\n", root->data);
    print_binary(root->left, level + 1);
    print_binary(root->right, level + 1);
}

int main(void) {
    int counter = 0;
    printf("Create a general tree. -1 creates no node.\n");
    GeneralNode *general = read_general_tree(&counter);
    if (!general) {
        printf("Empty tree.\n");
        return 0;
    }
    BinaryNode *binary = convert(general);
    printf("Resultant binary (left-child/right-sibling) tree:\n");
    print_binary(binary, 0);
    return 0;
}

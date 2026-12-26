#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->left = node->right = NULL;
    return node;
}

Node *insert(Node *root, int value) {
    if (!root) return create_node(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

Node *search_bst(Node *root, int key) {
    if (!root || root->data == key) return root;
    if (key < root->data) return search_bst(root->left, key);
    return search_bst(root->right, key);
}

void inorder(Node *root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main(void) {
    Node *root = NULL;
    int count, value, key;

    printf("Enter number of values to insert: ");
    if (scanf("%d", &count) != 1 || count < 0) {
        printf("Invalid count.\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("BST in-order traversal: ");
    inorder(root);
    printf("\nEnter key to search: ");
    scanf("%d", &key);

    if (search_bst(root, key))
        printf("Key %d found in the BST.\n", key);
    else
        printf("Key %d not found in the BST.\n", key);

    return 0;
}

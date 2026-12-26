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

Node *rotate_right(Node *root) {
    Node *left = root->left;
    root->left = left->right;
    left->right = root;
    return left;
}

Node *rotate_left(Node *root) {
    Node *right = root->right;
    root->right = right->left;
    right->left = root;
    return right;
}

Node *splay(Node *root, int key) {
    if (!root || root->data == key) return root;

    if (key < root->data) {
        if (!root->left) return root;
        if (key < root->left->data) {
            root->left->left = splay(root->left->left, key);
            root = rotate_right(root);
        } else if (key > root->left->data) {
            root->left->right = splay(root->left->right, key);
            if (root->left->right) root->left = rotate_left(root->left);
        }
        return root->left ? rotate_right(root) : root;
    }

    if (!root->right) return root;
    if (key > root->right->data) {
        root->right->right = splay(root->right->right, key);
        root = rotate_left(root);
    } else if (key < root->right->data) {
        root->right->left = splay(root->right->left, key);
        if (root->right->left) root->right = rotate_right(root->right);
    }
    return root->right ? rotate_left(root) : root;
}

Node *insert(Node *root, int value) {
    if (!root) return create_node(value);
    root = splay(root, value);
    if (root->data == value) return root;

    Node *node = create_node(value);
    if (value < root->data) {
        node->right = root;
        node->left = root->left;
        root->left = NULL;
    } else {
        node->left = root;
        node->right = root->right;
        root->right = NULL;
    }
    return node;
}

void print_inorder(Node *root) {
    if (!root) return;
    print_inorder(root->left);
    printf("%d ", root->data);
    print_inorder(root->right);
}

void print_level(Node *root, int level) {
    if (!root) return;
    print_level(root->right, level + 1);
    for (int i = 0; i < level; i++) printf("    ");
    printf("%d\n", root->data);
    print_level(root->left, level + 1);
}

int main(void) {
    int values[] = {15, 25, 2, 4, 3, 1, 50};
    Node *root = NULL;
    int count = (int)(sizeof(values) / sizeof(values[0]));

    for (int i = 0; i < count; i++) {
        root = insert(root, values[i]);
        printf("Inserted %d\n", values[i]);
    }

    printf("Splay in-order traversal: ");
    print_inorder(root);
    printf("\nSplay tree (rotated view):\n");
    print_level(root, 0);
    return 0;
}

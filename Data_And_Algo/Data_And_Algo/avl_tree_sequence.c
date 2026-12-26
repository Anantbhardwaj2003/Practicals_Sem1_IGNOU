#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

int height(Node *node) {
    return node ? node->height : 0;
}

int maximum(int first, int second) {
    return first > second ? first : second;
}

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->height = 1;
    node->left = node->right = NULL;
    return node;
}

Node *rotate_right(Node *y) {
    Node *x = y->left;
    Node *middle = x->right;
    x->right = y;
    y->left = middle;
    y->height = maximum(height(y->left), height(y->right)) + 1;
    x->height = maximum(height(x->left), height(x->right)) + 1;
    return x;
}

Node *rotate_left(Node *x) {
    Node *y = x->right;
    Node *middle = y->left;
    y->left = x;
    x->right = middle;
    x->height = maximum(height(x->left), height(x->right)) + 1;
    y->height = maximum(height(y->left), height(y->right)) + 1;
    return y;
}

int balance_factor(Node *node) {
    return node ? height(node->left) - height(node->right) : 0;
}

Node *insert_avl(Node *root, int value) {
    if (!root) return create_node(value);

    if (value < root->data)
        root->left = insert_avl(root->left, value);
    else if (value > root->data)
        root->right = insert_avl(root->right, value);
    else
        return root;

    root->height = maximum(height(root->left), height(root->right)) + 1;
    int balance = balance_factor(root);

    if (balance > 1 && value < root->left->data)
        return rotate_right(root);

    if (balance < -1 && value > root->right->data)
        return rotate_left(root);

    if (balance > 1 && value > root->left->data) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }

    if (balance < -1 && value < root->right->data) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }

    return root;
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
    int count = (int)(sizeof(values) / sizeof(values[0]));
    Node *root = NULL;

    for (int i = 0; i < count; i++) {
        root = insert_avl(root, values[i]);
        printf("Inserted %d\n", values[i]);
    }

    printf("AVL in-order traversal: ");
    print_inorder(root);
    printf("\nAVL tree (rotated view):\n");
    print_level(root, 0);
    return 0;
}

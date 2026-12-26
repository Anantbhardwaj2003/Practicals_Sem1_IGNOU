#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    int level;
    struct Node *left;
    struct Node *right;
} Node;

Node *nil_node;

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->level = 1;
    node->left = node->right = nil_node;
    return node;
}

Node *skew(Node *node) {
    if (node != nil_node &&
        node->left != nil_node &&
        node->left->level == node->level) {
        Node *left = node->left;
        node->left = left->right;
        left->right = node;
        return left;
    }
    return node;
}

Node *split(Node *node) {
    if (node != nil_node &&
        node->right != nil_node &&
        node->right->right != nil_node &&
        node->right->right->level == node->level) {
        Node *right = node->right;
        node->right = right->left;
        right->left = node;
        right->level++;
        return right;
    }
    return node;
}

Node *insert(Node *root, int value) {
    if (root == nil_node) return create_node(value);
    if (value < root->data) root->left = insert(root->left, value);
    else if (value > root->data) root->right = insert(root->right, value);
    else return root;

    root = skew(root);
    root = split(root);
    return root;
}

Node *predecessor(Node *root) {
    Node *current = root->left;
    while (current->right != nil_node) current = current->right;
    return current;
}

Node *successor(Node *root) {
    Node *current = root->right;
    while (current->left != nil_node) current = current->left;
    return current;
}

Node *decrease_level(Node *root) {
    int should_be = 1;
    if (root->left->level < should_be) should_be = root->left->level;
    if (root->right->level < should_be) should_be = root->right->level;
    if (should_be < root->level) {
        root->level = should_be;
        if (root->right->level > should_be)
            root->right->level = should_be;
    }
    return root;
}

Node *rebalance(Node *root) {
    root = decrease_level(root);
    root = skew(root);
    if (root->right != nil_node) root->right = skew(root->right);
    if (root->right != nil_node && root->right->right != nil_node)
        root->right->right = skew(root->right->right);
    root = split(root);
    if (root->right != nil_node) root->right = split(root->right);
    return root;
}

Node *delete(Node *root, int value) {
    if (root == nil_node) return root;

    if (value < root->data)
        root->left = delete(root->left, value);
    else if (value > root->data)
        root->right = delete(root->right, value);
    else {
        if (root->left == nil_node && root->right == nil_node) {
            free(root);
            return nil_node;
        }
        if (root->left != nil_node) {
            Node *previous = predecessor(root);
            root->data = previous->data;
            root->left = delete(root->left, previous->data);
        } else {
            Node *next = successor(root);
            root->data = next->data;
            root->right = delete(root->right, next->data);
        }
    }

    return rebalance(root);
}

void inorder(Node *root) {
    if (root == nil_node) return;
    inorder(root->left);
    printf("%d(level %d) ", root->data, root->level);
    inorder(root->right);
}

int main(void) {
    nil_node = (Node *)calloc(1, sizeof(Node));
    nil_node->level = 0;
    nil_node->left = nil_node->right = nil_node;
    Node *root = nil_node;
    int choice, value;

    while (1) {
        printf("\n1 Insert  2 Delete  3 Display  4 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Value: ");
            scanf("%d", &value);
            root = insert(root, value);
        } else if (choice == 2) {
            printf("Value: ");
            scanf("%d", &value);
            root = delete(root, value);
        } else if (choice == 3) {
            printf("In-order: ");
            inorder(root);
            printf("\n");
        } else if (choice == 4) break;
    }
    return 0;
}

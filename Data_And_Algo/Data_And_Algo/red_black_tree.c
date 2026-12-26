#include <stdio.h>
#include <stdlib.h>

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int data;
    Color color;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
} Node;

Node *nil_node;

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->color = RED;
    node->left = node->right = node->parent = nil_node;
    return node;
}

void left_rotate(Node **root, Node *x) {
    Node *y = x->right;
    x->right = y->left;
    if (y->left != nil_node) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == nil_node) *root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void right_rotate(Node **root, Node *y) {
    Node *x = y->left;
    y->left = x->right;
    if (x->right != nil_node) x->right->parent = y;
    x->parent = y->parent;
    if (y->parent == nil_node) *root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    x->right = y;
    y->parent = x;
}

void fix_insert(Node **root, Node *node) {
    while (node->parent->color == RED) {
        if (node->parent == node->parent->parent->left) {
            Node *uncle = node->parent->parent->right;
            if (uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    left_rotate(root, node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                right_rotate(root, node->parent->parent);
            }
        } else {
            Node *uncle = node->parent->parent->left;
            if (uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    node = node->parent;
                    right_rotate(root, node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                left_rotate(root, node->parent->parent);
            }
        }
    }
    (*root)->color = BLACK;
}

Node *insert(Node **root, int value) {
    Node *parent = nil_node;
    Node *current = *root;
    while (current != nil_node) {
        parent = current;
        if (value < current->data) current = current->left;
        else if (value > current->data) current = current->right;
        else return *root;
    }

    Node *node = create_node(value);
    node->parent = parent;
    if (parent == nil_node) *root = node;
    else if (value < parent->data) parent->left = node;
    else parent->right = node;
    fix_insert(root, node);
    return *root;
}

Node *minimum(Node *node) {
    while (node->left != nil_node) node = node->left;
    return node;
}

void transplant(Node **root, Node *old_node, Node *new_node) {
    if (old_node->parent == nil_node) *root = new_node;
    else if (old_node == old_node->parent->left)
        old_node->parent->left = new_node;
    else old_node->parent->right = new_node;
    new_node->parent = old_node->parent;
}

void fix_delete(Node **root, Node *node) {
    while (node != *root && node->color == BLACK) {
        if (node == node->parent->left) {
            Node *sibling = node->parent->right;
            if (sibling->color == RED) {
                sibling->color = BLACK;
                node->parent->color = RED;
                left_rotate(root, node->parent);
                sibling = node->parent->right;
            }
            if (sibling->left->color == BLACK &&
                sibling->right->color == BLACK) {
                sibling->color = RED;
                node = node->parent;
            } else {
                if (sibling->right->color == BLACK) {
                    sibling->left->color = BLACK;
                    sibling->color = RED;
                    right_rotate(root, sibling);
                    sibling = node->parent->right;
                }
                sibling->color = node->parent->color;
                node->parent->color = BLACK;
                sibling->right->color = BLACK;
                left_rotate(root, node->parent);
                node = *root;
            }
        } else {
            Node *sibling = node->parent->left;
            if (sibling->color == RED) {
                sibling->color = BLACK;
                node->parent->color = RED;
                right_rotate(root, node->parent);
                sibling = node->parent->left;
            }
            if (sibling->right->color == BLACK &&
                sibling->left->color == BLACK) {
                sibling->color = RED;
                node = node->parent;
            } else {
                if (sibling->left->color == BLACK) {
                    sibling->right->color = BLACK;
                    sibling->color = RED;
                    left_rotate(root, sibling);
                    sibling = node->parent->left;
                }
                sibling->color = node->parent->color;
                node->parent->color = BLACK;
                sibling->left->color = BLACK;
                right_rotate(root, node->parent);
                node = *root;
            }
        }
    }
    node->color = BLACK;
}

Node *search(Node *root, int value) {
    while (root != nil_node) {
        if (value == root->data) return root;
        root = value < root->data ? root->left : root->right;
    }
    return nil_node;
}

void delete_node(Node **root, int value) {
    Node *z = search(*root, value);
    if (z == nil_node) {
        printf("Value %d not found.\n", value);
        return;
    }
    Node *y = z, *x;
    Color original = y->color;
    if (z->left == nil_node) {
        x = z->right;
        transplant(root, z, z->right);
    } else if (z->right == nil_node) {
        x = z->left;
        transplant(root, z, z->left);
    } else {
        y = minimum(z->right);
        original = y->color;
        x = y->right;
        if (y->parent == z) x->parent = y;
        else {
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    free(z);
    if (original == BLACK) fix_delete(root, x);
}

void inorder(Node *root) {
    if (root == nil_node) return;
    inorder(root->left);
    printf("%d(%c) ", root->data, root->color == RED ? 'R' : 'B');
    inorder(root->right);
}

int main(void) {
    nil_node = (Node *)calloc(1, sizeof(Node));
    nil_node->color = BLACK;
    nil_node->left = nil_node->right = nil_node->parent = nil_node;
    Node *root = nil_node;
    int choice, value;

    while (1) {
        printf("\n1 Insert  2 Delete  3 Display  4 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Value: ");
            scanf("%d", &value);
            insert(&root, value);
        } else if (choice == 2) {
            printf("Value: ");
            scanf("%d", &value);
            delete_node(&root, value);
        } else if (choice == 3) {
            printf("In-order: ");
            inorder(root);
            printf("\n");
        } else if (choice == 4) break;
    }
    return 0;
}

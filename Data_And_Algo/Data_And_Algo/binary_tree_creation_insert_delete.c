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

Node *insert_bst(Node *root, int value) {
    if (!root) return create_node(value);
    if (value < root->data) root->left = insert_bst(root->left, value);
    else if (value > root->data) root->right = insert_bst(root->right, value);
    return root;
}

Node *find_minimum(Node *node) {
    while (node && node->left) node = node->left;
    return node;
}

Node *delete_bst(Node *root, int value) {
    if (!root) return NULL;
    if (value < root->data) root->left = delete_bst(root->left, value);
    else if (value > root->data) root->right = delete_bst(root->right, value);
    else {
        if (!root->left) {
            Node *temporary = root->right;
            free(root);
            return temporary;
        }
        if (!root->right) {
            Node *temporary = root->left;
            free(root);
            return temporary;
        }
        Node *successor = find_minimum(root->right);
        root->data = successor->data;
        root->right = delete_bst(root->right, successor->data);
    }
    return root;
}

void print_inorder(Node *root) {
    if (!root) return;
    print_inorder(root->left);
    printf("%d ", root->data);
    print_inorder(root->right);
}

int main(void) {
    Node *root = NULL;
    int count, value, choice;

    printf("Enter initial number of nodes: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &value);
        root = insert_bst(root, value);
    }

    printf("In-order: ");
    print_inorder(root);
    printf("\n1 Insert  2 Delete  3 Exit\n");
    while (1) {
        printf("Choice: ");
        scanf("%d", &choice);
        if (choice == 3) break;
        if (choice == 1 || choice == 2) {
            printf("Value: ");
            scanf("%d", &value);
            if (choice == 1) root = insert_bst(root, value);
            else root = delete_bst(root, value);
            printf("In-order: ");
            print_inorder(root);
            printf("\n");
        }
    }
    return 0;
}

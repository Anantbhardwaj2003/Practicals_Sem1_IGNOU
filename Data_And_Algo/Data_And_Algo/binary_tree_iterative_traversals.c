#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *items[SIZE];
    int top;
} NodeStack;

void push(NodeStack *stack, Node *node) {
    if (stack->top < SIZE - 1) stack->items[++stack->top] = node;
}

Node *pop(NodeStack *stack) {
    return stack->top >= 0 ? stack->items[(stack->top)--] : NULL;
}

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->left = node->right = NULL;
    return node;
}

void preorder(Node *root) {
    NodeStack stack = {{0}, -1};
    if (root) push(&stack, root);
    printf("Pre-order: ");
    while (stack.top >= 0) {
        Node *node = pop(&stack);
        printf("%d ", node->data);
        if (node->right) push(&stack, node->right);
        if (node->left) push(&stack, node->left);
    }
    printf("\n");
}

void inorder(Node *root) {
    NodeStack stack = {{0}, -1};
    Node *current = root;
    printf("In-order: ");
    while (current || stack.top >= 0) {
        while (current) {
            push(&stack, current);
            current = current->left;
        }
        current = pop(&stack);
        printf("%d ", current->data);
        current = current->right;
    }
    printf("\n");
}

void postorder(Node *root) {
    NodeStack stack = {{0}, -1};
    Node *current = root;
    Node *last_visited = NULL;
    printf("Post-order: ");
    while (current || stack.top >= 0) {
        if (current) {
            push(&stack, current);
            current = current->left;
        } else {
            Node *top = stack.items[stack.top];
            if (top->right && last_visited != top->right) {
                current = top->right;
            } else {
                pop(&stack);
                printf("%d ", top->data);
                last_visited = top;
            }
        }
    }
    printf("\n");
}

int main(void) {
    /* Fixed sample tree: 1 -> (2, 3), 2 -> (4, 5). */
    Node *root = create_node(1);
    root->left = create_node(2);
    root->right = create_node(3);
    root->left->left = create_node(4);
    root->left->right = create_node(5);

    preorder(root);
    inorder(root);
    postorder(root);
    return 0;
}

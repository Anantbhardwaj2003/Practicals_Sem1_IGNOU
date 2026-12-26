#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *create_list(int count) {
    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < count; i++) {
        int value;
        printf("Enter value %d: ", i + 1);
        scanf("%d", &value);
        Node *node = (Node *)malloc(sizeof(Node));
        node->data = value;
        node->next = NULL;
        if (!head) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void delete_value(Node **head, int value) {
    Node *current = *head;
    if (current && current->data == value) {
        *head = current->next;
        free(current);
        return;
    }
    Node *previous = NULL;
    while (current && current->data != value) {
        previous = current;
        current = current->next;
    }
    if (!current) {
        printf("Value not found.\n");
        return;
    }
    previous->next = current->next;
    free(current);
}

void print_list(Node *head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main(void) {
    int count, value;
    printf("Enter number of nodes: ");
    scanf("%d", &count);
    Node *head = create_list(count);
    print_list(head);
    printf("Enter value to delete: ");
    scanf("%d", &value);
    delete_value(&head, value);
    print_list(head);
    return 0;
}

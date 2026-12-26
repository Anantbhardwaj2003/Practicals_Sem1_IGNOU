#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *previous;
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
        node->previous = tail;
        node->next = NULL;
        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}

void delete_value(Node **head, int value) {
    Node *current = *head;
    while (current && current->data != value) current = current->next;
    if (!current) {
        printf("Value not found.\n");
        return;
    }
    if (current->previous) current->previous->next = current->next;
    else *head = current->next;
    if (current->next) current->next->previous = current->previous;
    free(current);
}

void print_forward(Node *head) {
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
    print_forward(head);
    printf("Enter value to delete: ");
    scanf("%d", &value);
    delete_value(&head, value);
    print_forward(head);
    return 0;
}

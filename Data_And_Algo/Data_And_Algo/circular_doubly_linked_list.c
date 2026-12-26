#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *previous;
    struct Node *next;
} Node;

Node *create_circular_list(int count) {
    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < count; i++) {
        int value;
        printf("Enter value %d: ", i + 1);
        scanf("%d", &value);
        Node *node = (Node *)malloc(sizeof(Node));
        node->data = value;
        if (!head) {
            head = tail = node;
            node->previous = node;
            node->next = node;
        } else {
            node->previous = tail;
            node->next = head;
            tail->next = node;
            head->previous = node;
            tail = node;
        }
    }
    return head;
}

void delete_value(Node **head, int value) {
    if (!*head) return;
    Node *current = *head;
    do {
        if (current->data == value) break;
        current = current->next;
    } while (current != *head);

    if (current->data != value) {
        printf("Value not found.\n");
        return;
    }
    if (current->next == current) {
        free(current);
        *head = NULL;
        return;
    }
    current->previous->next = current->next;
    current->next->previous = current->previous;
    if (current == *head) *head = current->next;
    free(current);
}

void print_circular(Node *head) {
    if (!head) {
        printf("Empty\n");
        return;
    }
    Node *current = head;
    do {
        printf("%d ", current->data);
        current = current->next;
    } while (current != head);
    printf("\n");
}

int main(void) {
    int count, value;
    printf("Enter number of nodes: ");
    scanf("%d", &count);
    Node *head = create_circular_list(count);
    print_circular(head);
    printf("Enter value to delete: ");
    scanf("%d", &value);
    delete_value(&head, value);
    print_circular(head);
    return 0;
}

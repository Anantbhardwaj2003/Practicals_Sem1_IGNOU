#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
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
        if (!head) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }
    if (tail) tail->next = head;
    return head;
}

void delete_value(Node **head, int value) {
    if (!*head) return;
    Node *current = *head, *previous = NULL;
    do {
        if (current->data == value) break;
        previous = current;
        current = current->next;
    } while (current != *head);

    if (current->data != value) {
        printf("Value not found.\n");
        return;
    }

    if (current == *head && current->next == *head) {
        free(current);
        *head = NULL;
        return;
    }

    if (current == *head) {
        Node *tail = *head;
        while (tail->next != *head) tail = tail->next;
        tail->next = current->next;
        *head = current->next;
    } else {
        previous->next = current->next;
    }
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

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *read_list(void) {
    int count;
    Node *head = NULL, *tail = NULL;
    printf("Enter number of elements: ");
    scanf("%d", &count);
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

Node *sort_list(Node *head) {
    if (!head) return head;
    for (Node *i = head; i; i = i->next) {
        for (Node *j = i->next; j; j = j->next) {
            if (i->data > j->data) {
                int temporary = i->data;
                i->data = j->data;
                j->data = temporary;
            }
        }
    }
    return head;
}

Node *insert_sorted(Node *head, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->next = NULL;

    if (!head || value < head->data) {
        node->next = head;
        return node;
    }

    Node *current = head;
    while (current->next && current->next->data < value) {
        current = current->next;
    }
    node->next = current->next;
    current->next = node;
    return head;
}

void print_list(Node *head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main(void) {
    Node *head = read_list();
    head = sort_list(head);
    printf("Sorted list: ");
    print_list(head);

    int value;
    printf("Enter integer to insert: ");
    scanf("%d", &value);
    head = insert_sorted(head, value);
    printf("Final list: ");
    print_list(head);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *read_list(const char *name) {
    int count;
    Node *head = NULL, *tail = NULL;
    printf("Enter number of elements in list %s: ", name);
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        int value;
        printf("Enter %s value %d: ", name, i + 1);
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

int contains(Node *head, int value) {
    while (head) {
        if (head->data == value) return 1;
        head = head->next;
    }
    return 0;
}

void print_common(Node *a, Node *b) {
    Node *seen = NULL, *tail = NULL;
    printf("Common elements: ");
    while (a) {
        if (contains(b, a->data) && !contains(seen, a->data)) {
            printf("%d ", a->data);
            Node *node = (Node *)malloc(sizeof(Node));
            node->data = a->data;
            node->next = NULL;
            if (!seen) seen = tail = node;
            else {
                tail->next = node;
                tail = node;
            }
        }
        a = a->next;
    }
    printf("\n");
}

int main(void) {
    Node *a = read_list("A");
    Node *b = read_list("B");
    print_common(a, b);
    return 0;
}

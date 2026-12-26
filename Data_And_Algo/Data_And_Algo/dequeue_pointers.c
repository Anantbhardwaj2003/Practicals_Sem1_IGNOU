#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *previous;
    struct Node *next;
} Node;

typedef struct {
    Node *front;
    Node *rear;
} Dequeue;

void initialize(Dequeue *dq) {
    dq->front = dq->rear = NULL;
}

void insert_front(Dequeue *dq, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->previous = NULL;
    node->next = dq->front;
    if (dq->front) dq->front->previous = node;
    else dq->rear = node;
    dq->front = node;
}

void insert_rear(Dequeue *dq, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->next = NULL;
    node->previous = dq->rear;
    if (dq->rear) dq->rear->next = node;
    else dq->front = node;
    dq->rear = node;
}

void delete_front(Dequeue *dq) {
    if (!dq->front) {
        printf("Dequeue is empty.\n");
        return;
    }
    Node *node = dq->front;
    printf("Deleted: %d\n", node->data);
    dq->front = node->next;
    if (dq->front) dq->front->previous = NULL;
    else dq->rear = NULL;
    free(node);
}

void delete_rear(Dequeue *dq) {
    if (!dq->rear) {
        printf("Dequeue is empty.\n");
        return;
    }
    Node *node = dq->rear;
    printf("Deleted: %d\n", node->data);
    dq->rear = node->previous;
    if (dq->rear) dq->rear->next = NULL;
    else dq->front = NULL;
    free(node);
}

void display(Dequeue *dq) {
    if (!dq->front) {
        printf("Dequeue is empty.\n");
        return;
    }
    printf("Dequeue: ");
    for (Node *current = dq->front; current; current = current->next) {
        printf("%d ", current->data);
    }
    printf("\n");
}

int main(void) {
    Dequeue dq;
    initialize(&dq);
    int choice, value;

    while (1) {
        printf("\n1 Insert Front  2 Insert Rear  3 Delete Front\n");
        printf("4 Delete Rear   5 Display      6 Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            printf("Value: ");
            scanf("%d", &value);
            if (choice == 1) insert_front(&dq, value);
            else insert_rear(&dq, value);
        } else if (choice == 3) delete_front(&dq);
        else if (choice == 4) delete_rear(&dq);
        else if (choice == 5) display(&dq);
        else if (choice == 6) break;
        else printf("Invalid choice.\n");
    }
    return 0;
}

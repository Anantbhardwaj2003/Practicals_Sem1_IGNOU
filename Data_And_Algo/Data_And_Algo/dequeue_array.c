#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

typedef struct {
    int items[SIZE];
    int front;
    int rear;
} Dequeue;

void initialize(Dequeue *dq) {
    dq->front = -1;
    dq->rear = -1;
}

int is_empty(Dequeue *dq) {
    return dq->front == -1;
}

int is_full(Dequeue *dq) {
    return (dq->front == 0 && dq->rear == SIZE - 1) ||
           (dq->front == dq->rear + 1);
}

void insert_front(Dequeue *dq, int value) {
    if (is_full(dq)) {
        printf("Dequeue is full.\n");
        return;
    }
    if (is_empty(dq)) {
        dq->front = dq->rear = 0;
    } else if (dq->front == 0) {
        dq->front = SIZE - 1;
    } else {
        dq->front--;
    }
    dq->items[dq->front] = value;
}

void insert_rear(Dequeue *dq, int value) {
    if (is_full(dq)) {
        printf("Dequeue is full.\n");
        return;
    }
    if (is_empty(dq)) {
        dq->front = dq->rear = 0;
    } else if (dq->rear == SIZE - 1) {
        dq->rear = 0;
    } else {
        dq->rear++;
    }
    dq->items[dq->rear] = value;
}

void delete_front(Dequeue *dq) {
    if (is_empty(dq)) {
        printf("Dequeue is empty.\n");
        return;
    }
    printf("Deleted: %d\n", dq->items[dq->front]);
    if (dq->front == dq->rear) {
        dq->front = dq->rear = -1;
    } else if (dq->front == SIZE - 1) {
        dq->front = 0;
    } else {
        dq->front++;
    }
}

void delete_rear(Dequeue *dq) {
    if (is_empty(dq)) {
        printf("Dequeue is empty.\n");
        return;
    }
    printf("Deleted: %d\n", dq->items[dq->rear]);
    if (dq->front == dq->rear) {
        dq->front = dq->rear = -1;
    } else if (dq->rear == 0) {
        dq->rear = SIZE - 1;
    } else {
        dq->rear--;
    }
}

void display(Dequeue *dq) {
    if (is_empty(dq)) {
        printf("Dequeue is empty.\n");
        return;
    }
    printf("Dequeue: ");
    int i = dq->front;
    while (1) {
        printf("%d ", dq->items[i]);
        if (i == dq->rear) break;
        i = (i + 1) % SIZE;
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

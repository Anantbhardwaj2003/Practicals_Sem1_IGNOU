#include <stdio.h>

#define SIZE 100

typedef struct {
    int items[SIZE];
    int front;
    int rear;
} Queue;

void initialize(Queue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

int is_empty(Queue *queue) {
    return queue->rear < queue->front;
}

void enqueue(Queue *queue, int value) {
    if (queue->rear >= SIZE - 1) {
        printf("Queue overflow.\n");
        return;
    }
    queue->items[++queue->rear] = value;
}

int dequeue(Queue *queue) {
    return queue->items[queue->front++];
}

int main(void) {
    Queue first, second;
    initialize(&first);
    initialize(&second);
    int choice, value;

    while (1) {
        printf("\n1 Push  2 Pop  3 Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Value: ");
            scanf("%d", &value);
            enqueue(&second, value);
            while (!is_empty(&first)) {
                enqueue(&second, dequeue(&first));
            }

            Queue temporary = first;
            first = second;
            second = temporary;
            initialize(&second);
        } else if (choice == 2) {
            if (is_empty(&first)) {
                printf("Stack is empty.\n");
            } else {
                printf("Popped: %d\n", dequeue(&first));
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}

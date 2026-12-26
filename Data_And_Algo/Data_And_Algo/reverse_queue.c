#include <stdio.h>
#include <stdlib.h>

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

int empty(Queue *queue) {
    return queue->rear < queue->front;
}

void enqueue(Queue *queue, int value) {
    if (queue->rear >= SIZE - 1) {
        printf("Queue is full.\n");
        return;
    }
    queue->items[++queue->rear] = value;
}

int dequeue(Queue *queue) {
    return queue->items[queue->front++];
}

void push_stack(int stack[], int *top, int value) {
    stack[++(*top)] = value;
}

int pop_stack(int stack[], int *top) {
    return stack[(*top)--];
}

int main(void) {
    Queue queue;
    int stack[SIZE], top = -1;
    int count, value;
    initialize(&queue);

    printf("Enter number of elements: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &value);
        enqueue(&queue, value);
    }

    while (!empty(&queue)) {
        push_stack(stack, &top, dequeue(&queue));
    }
    while (top >= 0) {
        enqueue(&queue, pop_stack(stack, &top));
    }

    printf("Reversed queue: ");
    while (!empty(&queue)) {
        printf("%d ", dequeue(&queue));
    }
    printf("\n");
    return 0;
}

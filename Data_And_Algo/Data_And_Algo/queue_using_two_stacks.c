#include <stdio.h>

#define SIZE 100

typedef struct {
    int items[SIZE];
    int top;
} Stack;

void initialize(Stack *stack) {
    stack->top = -1;
}

void push(Stack *stack, int value) {
    if (stack->top >= SIZE - 1) {
        printf("Stack overflow.\n");
        return;
    }
    stack->items[++stack->top] = value;
}

int pop(Stack *stack) {
    if (stack->top < 0) return -1;
    return stack->items[(stack->top)--];
}

int is_empty(Stack *stack) {
    return stack->top < 0;
}

void transfer(Stack *source, Stack *destination) {
    while (!is_empty(source)) {
        push(destination, pop(source));
    }
}

int main(void) {
    Stack input, output;
    initialize(&input);
    initialize(&output);
    int choice, value;

    while (1) {
        printf("\n1 Enqueue  2 Dequeue  3 Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Value: ");
            scanf("%d", &value);
            push(&input, value);
        } else if (choice == 2) {
            if (is_empty(&output)) transfer(&input, &output);
            if (is_empty(&output)) {
                printf("Queue is empty.\n");
            } else {
                printf("Dequeued: %d\n", pop(&output));
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}

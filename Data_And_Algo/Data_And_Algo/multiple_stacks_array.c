#include <stdio.h>

#define ARRAY_SIZE 30
#define STACK_COUNT 3

int main(void) {
    int array[ARRAY_SIZE];
    int partition_size = ARRAY_SIZE / STACK_COUNT;
    int tops[STACK_COUNT];

    for (int i = 0; i < STACK_COUNT; i++) {
        tops[i] = i * partition_size - 1;
    }

    int choice, stack, value;

    while (1) {
        printf("\n1 Push\n2 Pop\n3 Display\n4 Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            return 0;
        }

        if (choice == 4) {
            break;
        }

        if (choice == 1) {
            printf("Enter stack number (1-%d): ", STACK_COUNT);
            scanf("%d", &stack);
            printf("Enter value: ");
            scanf("%d", &value);

            stack--;
            int partition_end = (stack + 1) * partition_size - 1;
            if (stack < 0 || stack >= STACK_COUNT) {
                printf("Invalid stack number.\n");
            } else if (tops[stack] >= partition_end) {
                printf("Stack %d is full.\n", stack + 1);
            } else {
                array[++tops[stack]] = value;
            }
        } else if (choice == 2) {
            printf("Enter stack number (1-%d): ", STACK_COUNT);
            scanf("%d", &stack);
            stack--;
            int partition_start = stack * partition_size;

            if (stack < 0 || stack >= STACK_COUNT) {
                printf("Invalid stack number.\n");
            } else if (tops[stack] < partition_start) {
                printf("Stack %d is empty.\n", stack + 1);
            } else {
                printf("Popped: %d\n", array[tops[stack]--]);
            }
        } else if (choice == 3) {
            printf("Enter stack number (1-%d): ", STACK_COUNT);
            scanf("%d", &stack);
            stack--;
            int partition_start = stack * partition_size;

            if (stack < 0 || stack >= STACK_COUNT) {
                printf("Invalid stack number.\n");
            } else if (tops[stack] < partition_start) {
                printf("Stack %d is empty.\n", stack + 1);
            } else {
                printf("Stack %d: ", stack + 1);
                for (int i = partition_start; i <= tops[stack]; i++) {
                    printf("%d ", array[i]);
                }
                printf("\n");
            }
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

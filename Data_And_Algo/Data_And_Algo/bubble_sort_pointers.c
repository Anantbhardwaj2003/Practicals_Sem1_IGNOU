#include <stdio.h>

void swap(int *first, int *second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

void bubble_sort(int *start, int *end) {
    for (int *i = start; i < end; i++) {
        int swapped = 0;
        for (int *j = start; j < end - (i - start) - 1; j++) {
            if (*j > *(j + 1)) {
                swap(j, j + 1);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

int main(void) {
    int values[100], count;
    printf("Enter number of elements: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &values[i]);
    }

    bubble_sort(values, values + count);
    printf("Sorted array: ");
    for (int i = 0; i < count; i++) printf("%d ", values[i]);
    printf("\n");
    return 0;
}

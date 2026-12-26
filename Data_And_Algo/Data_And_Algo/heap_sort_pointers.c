#include <stdio.h>

void swap(int *first, int *second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

void heapify(int *array, int size, int root) {
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;

    if (left < size && *(array + left) > *(array + largest)) largest = left;
    if (right < size && *(array + right) > *(array + largest)) largest = right;

    if (largest != root) {
        swap(array + root, array + largest);
        heapify(array, size, largest);
    }
}

void heap_sort(int *array, int size) {
    for (int i = size / 2 - 1; i >= 0; i--) heapify(array, size, i);
    for (int i = size - 1; i > 0; i--) {
        swap(array, array + i);
        heapify(array, i, 0);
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

    heap_sort(values, count);
    printf("Sorted array: ");
    for (int i = 0; i < count; i++) printf("%d ", values[i]);
    printf("\n");
    return 0;
}

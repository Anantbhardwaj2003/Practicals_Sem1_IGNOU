#include <stdio.h>

void swap(int *first, int *second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

int *partition(int *low, int *high) {
    int pivot = *high;
    int *i = low;

    for (int *j = low; j < high; j++) {
        if (*j <= pivot) {
            swap(i, j);
            i++;
        }
    }
    swap(i, high);
    return i;
}

void quick_sort(int *low, int *high) {
    if (low >= high) return;
    int *pivot = partition(low, high);
    if (pivot > low) {
        if (pivot - 1 >= low) quick_sort(low, pivot - 1);
    }
    if (pivot < high) quick_sort(pivot + 1, high);
}

int main(void) {
    int values[100], count;
    printf("Enter number of elements: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &values[i]);
    }

    if (count > 1) quick_sort(values, values + count - 1);
    printf("Sorted array: ");
    for (int i = 0; i < count; i++) printf("%d ", values[i]);
    printf("\n");
    return 0;
}

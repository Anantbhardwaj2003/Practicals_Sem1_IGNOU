#include <stdio.h>
#include <stdlib.h>

void merge(int *start, int *middle, int *end) {
    int left_size = (int)(middle - start);
    int right_size = (int)(end - middle);
    int *left = (int *)malloc((size_t)left_size * sizeof(int));
    int *right = (int *)malloc((size_t)right_size * sizeof(int));

    for (int i = 0; i < left_size; i++) left[i] = start[i];
    for (int i = 0; i < right_size; i++) right[i] = middle[i];

    int i = 0, j = 0, k = 0;
    while (i < left_size && j < right_size) {
        if (left[i] <= right[j]) start[k++] = left[i++];
        else start[k++] = right[j++];
    }
    while (i < left_size) start[k++] = left[i++];
    while (j < right_size) start[k++] = right[j++];

    free(left);
    free(right);
}

void merge_sort(int *start, int *end) {
    if (end - start <= 1) return;
    int *middle = start + (end - start) / 2;
    merge_sort(start, middle);
    merge_sort(middle, end);
    merge(start, middle, end);
}

int main(void) {
    int values[100], count;
    printf("Enter number of elements: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &values[i]);
    }

    merge_sort(values, values + count);
    printf("Sorted array: ");
    for (int i = 0; i < count; i++) printf("%d ", values[i]);
    printf("\n");
    return 0;
}

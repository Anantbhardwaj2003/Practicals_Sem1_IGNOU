#include <stdio.h>

int *binary_search(int *start, int *end, int key) {
    while (start < end) {
        int *middle = start + (end - start) / 2;
        if (*middle == key) return middle;
        if (*middle < key) start = middle + 1;
        else end = middle;
    }
    return NULL;
}

int main(void) {
    int values[100], count, key;
    printf("Enter number of sorted elements: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &values[i]);
    }
    printf("Enter key: ");
    scanf("%d", &key);

    int *result = binary_search(values, values + count, key);
    if (result)
        printf("Key found at 0-based index %ld.\n", result - values);
    else
        printf("Key not found.\n");
    return 0;
}

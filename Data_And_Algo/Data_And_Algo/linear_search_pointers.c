#include <stdio.h>

int *linear_search(int *start, int *end, int key) {
    for (int *current = start; current < end; current++) {
        if (*current == key) return current;
    }
    return NULL;
}

int main(void) {
    int values[100], count, key;
    printf("Enter number of elements: ");
    scanf("%d", &count);
    for (int i = 0; i < count; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &values[i]);
    }
    printf("Enter key: ");
    scanf("%d", &key);

    int *result = linear_search(values, values + count, key);
    if (result)
        printf("Key found at 0-based index %ld.\n", result - values);
    else
        printf("Key not found.\n");
    return 0;
}

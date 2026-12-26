#include <stdio.h>
#include <string.h>

#define STRING_COUNT 10
#define STRING_SIZE 100

int main(void) {
    char strings[STRING_COUNT][STRING_SIZE];

    printf("Enter %d strings:\n", STRING_COUNT);
    for (int i = 0; i < STRING_COUNT; i++) {
        scanf("%99s", strings[i]);
    }

    for (int i = 0; i < STRING_COUNT - 1; i++) {
        for (int j = i + 1; j < STRING_COUNT; j++) {
            if (strcmp(strings[i], strings[j]) > 0) {
                char temporary[STRING_SIZE];
                strcpy(temporary, strings[i]);
                strcpy(strings[i], strings[j]);
                strcpy(strings[j], temporary);
            }
        }
    }

    printf("Strings in lexicographic order:\n");
    for (int i = 0; i < STRING_COUNT; i++) {
        printf("%s\n", strings[i]);
    }

    return 0;
}

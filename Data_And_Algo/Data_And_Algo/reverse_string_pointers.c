#include <stdio.h>
#include <string.h>

#define SIZE 500

void reverse_string(char *start) {
    char *end = start + strlen(start) - 1;

    while (start < end) {
        char temporary = *start;
        *start = *end;
        *end = temporary;
        start++;
        end--;
    }
}

int main(void) {
    char text[SIZE];

    printf("Enter a string: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    reverse_string(text);
    printf("Reversed string: %s\n", text);

    return 0;
}

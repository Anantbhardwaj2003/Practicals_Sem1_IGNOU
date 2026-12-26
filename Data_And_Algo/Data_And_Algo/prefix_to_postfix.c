#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define SIZE 200

int is_operator(char character) {
    return character == '+' || character == '-' ||
           character == '*' || character == '/' ||
           character == '^';
}

void concatenate(char *destination, const char *first,
                 const char *second, char operator) {
    sprintf(destination, "%s%s%c", first, second, operator);
}

int main(void) {
    char prefix[SIZE], postfix[SIZE][SIZE];
    int top = -1;

    printf("Enter prefix expression (without spaces): ");
    scanf("%199s", prefix);

    int prefix_length = (int)strlen(prefix);
    for (int i = prefix_length - 1; i >= 0; i--) {
        char current = prefix[i];
        if (isalnum((unsigned char)current)) {
            postfix[++top][0] = current;
            postfix[top][1] = '\0';
        } else if (is_operator(current)) {
            if (top < 1) {
                printf("Invalid prefix expression.\n");
                return 0;
            }

            char *lower = postfix[top - 1];
            char *upper = postfix[top];
            char temporary[SIZE];
            concatenate(temporary, upper, lower, current);
            strcpy(postfix[top - 1], temporary);
            top--;
        } else {
            printf("Invalid character in expression: %c\n", current);
            return 0;
        }
    }

    if (top != 0) {
        printf("Invalid prefix expression.\n");
        return 0;
    }

    printf("Postfix expression: %s\n", postfix[0]);
    return 0;
}

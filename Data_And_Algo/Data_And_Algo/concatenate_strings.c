#include <stdio.h>
#include <string.h>

#define SIZE 500

int main(void) {
    char s1[SIZE], s2[SIZE];

    printf("Enter string S1: ");
    fgets(s1, sizeof(s1), stdin);
    s1[strcspn(s1, "\n")] = '\0';

    printf("Enter string S2: ");
    fgets(s2, sizeof(s2), stdin);
    s2[strcspn(s2, "\n")] = '\0';

    if (strlen(s1) + strlen(s2) >= SIZE) {
        printf("Concatenated string is too long.\n");
        return 0;
    }

    strcat(s1, s2);
    printf("Concatenated string: %s\n", s1);

    return 0;
}

#include <stdio.h>
#include <string.h>

#define SIZE 500

int main(void) {
    char s1[SIZE], s2[SIZE];
    int found = 0;

    printf("Enter string S1: ");
    fgets(s1, sizeof(s1), stdin);
    s1[strcspn(s1, "\n")] = '\0';

    printf("Enter string S2: ");
    fgets(s2, sizeof(s2), stdin);
    s2[strcspn(s2, "\n")] = '\0';

    if (strlen(s2) == 0) {
        printf("S2 must not be empty.\n");
        return 0;
    }

    int length1 = (int)strlen(s1);
    int length2 = (int)strlen(s2);

    for (int i = 0; i <= length1 - length2; i++) {
        int matches = 1;
        for (int j = 0; j < length2; j++) {
            if (s1[i + j] != s2[j]) {
                matches = 0;
                break;
            }
        }

        if (matches) {
            printf("Starting location: %d, ending location: %d\n",
                   i, i + length2 - 1);
            found = 1;
        }
    }

    if (!found) {
        printf("S2 is not a substring of S1.\n");
    }

    return 0;
}

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define TEXT_SIZE 5000
#define MAX_WORDS 1000
#define WORD_SIZE 100

typedef struct {
    char word[WORD_SIZE];
    int occurrences;
} WordFrequency;

int find_word(WordFrequency frequencies[], int count, const char *word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(frequencies[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

int main(void) {
    char paragraph[TEXT_SIZE];
    WordFrequency frequencies[MAX_WORDS];
    int count = 0;

    printf("Enter a paragraph:\n");
    fgets(paragraph, sizeof(paragraph), stdin);

    char word[WORD_SIZE];
    int word_length = 0;

    for (int i = 0; ; i++) {
        unsigned char character = (unsigned char)paragraph[i];

        if (isalpha(character) && word_length < WORD_SIZE - 1) {
            word[word_length++] = (char)tolower(character);
        } else {
            if (word_length > 0) {
                word[word_length] = '\0';
                int index = find_word(frequencies, count, word);

                if (index >= 0) {
                    frequencies[index].occurrences++;
                } else if (count < MAX_WORDS) {
                    strcpy(frequencies[count].word, word);
                    frequencies[count].occurrences = 1;
                    count++;
                }

                word_length = 0;
            }

            if (paragraph[i] == '\0') {
                break;
            }
        }
    }

    printf("\nWord\tOccurrences\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\n", frequencies[i].word, frequencies[i].occurrences);
    }

    return 0;
}

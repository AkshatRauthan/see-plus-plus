#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*
 * Converts a null-terminated string to lowercase.
 *
 * The string is modified in place.
 * The caller must provide a writable string.
 */
static void NormalizeWord(char *word) {
    if (word == NULL) {
        return;
    }

    for (size_t i = 0; word[i] != '\0'; i++) {
        /*
         * Convert to unsigned char before calling tolower().
         *
         * Passing a negative signed char to tolower() causes
         * undefined behavior.
         */
        unsigned char character = (unsigned char)word[i];

        word[i] = (char)tolower(character);
    }
}

/*
 * Normalizes every word in an array of strings.
 */
static void NormalizeWords(char **words, size_t count) {
    if (words == NULL) {
        return;
    }

    for (size_t i = 0; i < count; i++) {
        NormalizeWord(words[i]);
    }
}

/*
 * Demonstrates that differently capitalized strings become
 * identical after normalization.
 */
static size_t CountOccurrences(
    char *const words[],
    size_t count,
    const char *target
) {
    size_t occurrences = 0;

    if (words == NULL || target == NULL) {
        return 0;
    }

    for (size_t i = 0; i < count; i++) {
        if (strcmp(words[i], target) == 0) {
            occurrences++;
        }
    }

    return occurrences;
}

int main(void) {
    /*
     * Each string is stored in a writable character array.
     * String literals must not be modified.
     */
    char word1[] = "C";
    char word2[] = "Programming";
    char word3[] = "c";
    char word4[] = "PROGRAMMING";
    char word5[] = "Pointers";
    char word6[] = "C";

    char *words[] = {
        word1,
        word2,
        word3,
        word4,
        word5,
        word6
    };

    const size_t word_count = sizeof(words) / sizeof(words[0]);

    printf("Before normalization:\n");

    for (size_t i = 0; i < word_count; i++) {
        printf("%s\n", words[i]);
    }

    NormalizeWords(words, word_count);

    printf("\nAfter normalization:\n");

    for (size_t i = 0; i < word_count; i++) {
        printf("%s\n", words[i]);
    }

    printf("\nWord frequencies:\n");

    printf("c: %zu\n",
           CountOccurrences(words, word_count, "c"));

    printf("programming: %zu\n",
           CountOccurrences(words, word_count, "programming"));

    printf("pointers: %zu\n",
           CountOccurrences(words, word_count, "pointers"));

    return EXIT_SUCCESS;
}

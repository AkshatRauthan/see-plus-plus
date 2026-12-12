#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    char *word;
    size_t frequency;
} WordCount;

/*
 * Comparison callback for qsort().
 *
 * Sorting rules:
 *   1. Higher frequency comes first.
 *   2. Equal frequencies are sorted alphabetically.
 *
 * qsort() passes pointers to the array elements.
 * Since the array contains WordCount structures, both arguments
 * are interpreted as pointers to const WordCount.
 */
static int CompareWordCounts(const void *left, const void *right) {
    const WordCount *first = left;
    const WordCount *second = right;

    /*
     * Descending frequency order.
     *
     * Avoid subtraction because size_t is unsigned and subtraction
     * could wrap around.
     */
    if (first->frequency > second->frequency) {
        return -1;
    }

    if (first->frequency < second->frequency) {
        return 1;
    }

    /*
     * Equal frequencies: alphabetical order.
     *
     * strcmp() already returns a negative, zero, or positive value.
     */
    return strcmp(first->word, second->word);
}

/*
 * Displays the sorted word-frequency table.
 */
static void PrintWordCounts(const WordCount *entries, size_t count) {
    if (entries == NULL && count != 0) {
        return;
    }

    printf("%-18s %s\n", "WORD", "FREQUENCY");
    printf("--------------------------------\n");

    for (size_t i = 0; i < count; i++) {
        printf("%-18s %zu\n",
               entries[i].word,
               entries[i].frequency);
    }
}

int main(void) {
    /*
     * The word strings are string literals.
     * This demonstration only rearranges the structures,
     * not the characters inside those strings.
     */
    WordCount entries[] = {
        {"pointers", 2},
        {"c", 4},
        {"memory", 1},
        {"arrays", 2},
        {"programming", 2},
        {"functions", 3},
        {"callbacks", 3},
        {"strings", 1}
    };

    const size_t count = sizeof(entries) / sizeof(entries[0]);

    printf("Before sorting:\n\n");
    PrintWordCounts(entries, count);

    /*
     * qsort() sorts the array in place.
     *
     * Arguments:
     *   1. Array address
     *   2. Number of elements
     *   3. Size of each element
     *   4. Comparison callback
     */
    qsort(
        entries,
        count,
        sizeof(entries[0]),
        CompareWordCounts
    );

    printf("\nAfter sorting:\n\n");
    PrintWordCounts(entries, count);

    return EXIT_SUCCESS;
}

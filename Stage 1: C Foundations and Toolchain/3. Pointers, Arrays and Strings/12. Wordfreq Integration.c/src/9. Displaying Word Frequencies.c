#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    char *word;
    size_t frequency;
} WordCount;

/*
 * Sort by descending frequency.
 * Use alphabetical order to break frequency ties.
 */
static int CompareWordCounts(const void *left, const void *right) {
    const WordCount *first = left;
    const WordCount *second = right;

    if (first->frequency > second->frequency) {
        return -1;
    }

    if (first->frequency < second->frequency) {
        return 1;
    }

    return strcmp(first->word, second->word);
}

/*
 * Calculates the total number of word occurrences.
 *
 * Returns -1 if the sum would overflow.
 */
static int CalculateTotal(
    const WordCount *entries,
    size_t count,
    size_t *total
) {
    if ((entries == NULL && count != 0) || total == NULL) {
        return -1;
    }

    size_t sum = 0;

    for (size_t i = 0; i < count; i++) {
        if (entries[i].frequency > SIZE_MAX - sum) {
            return -1;
        }

        sum += entries[i].frequency;
    }

    *total = sum;

    return 0;
}

/*
 * Displays a selected number of entries.
 *
 * A limit of zero means display all entries.
 */
static void DisplayWordFrequencies(
    const WordCount *entries,
    size_t count,
    size_t total_words,
    size_t limit
) {
    if (entries == NULL && count != 0) {
        return;
    }

    if (count == 0 || total_words == 0) {
        printf("No words found.\n");
        return;
    }

    size_t displayed = count;

    if (limit != 0 && limit < displayed) {
        displayed = limit;
    }

    printf("%-18s %12s %12s\n",
           "WORD",
           "FREQUENCY",
           "PERCENTAGE");

    printf("--------------------------------------------------\n");

    for (size_t i = 0; i < displayed; i++) {
        /*
         * Convert before division to obtain a floating-point
         * percentage instead of integer division.
         */
        double percentage =
            ((double)entries[i].frequency / (double)total_words)
            * 100.0;

        printf("%-18s %12zu %11.2f%%\n",
               entries[i].word,
               entries[i].frequency,
               percentage);
    }

    printf("--------------------------------------------------\n");
    printf("Total words:  %zu\n", total_words);
    printf("Unique words: %zu\n", count);
    printf("Displayed:    %zu\n", displayed);
}

/*
 * Releases dynamically allocated word strings.
 */
static void FreeWordCounts(WordCount *entries, size_t count) {
    if (entries == NULL) {
        return;
    }

    for (size_t i = 0; i < count; i++) {
        free(entries[i].word);
    }
}

int main(void) {
    /*
     * Demonstration data.
     * The strings are string literals and are not owned allocations.
     * FreeWordCounts() is therefore not used for this array.
     */
    WordCount entries[] = {
        {"c", 12},
        {"programming", 8},
        {"pointers", 6},
        {"arrays", 5},
        {"memory", 4},
        {"functions", 3},
        {"callbacks", 2}
    };

    const size_t count = sizeof(entries) / sizeof(entries[0]);

    size_t total_words = 0;

    if (CalculateTotal(entries, count, &total_words) != 0) {
        fprintf(stderr, "Error: Could not calculate total frequency.\n");
        return EXIT_FAILURE;
    }

    qsort(
        entries,
        count,
        sizeof(entries[0]),
        CompareWordCounts
    );

    /*
     * Display only the five most frequent words.
     */
    const size_t top_n = 5;

    DisplayWordFrequencies(
        entries,
        count,
        total_words,
        top_n
    );

    return EXIT_SUCCESS;
}

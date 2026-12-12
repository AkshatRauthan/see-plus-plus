#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    char *word;
    size_t frequency;
} WordCount;

/*
 * Creates a WordCount entry.
 *
 * The function duplicates the supplied word so that the
 * resulting structure owns its own copy.
 */
static int CreateWordCount(
    WordCount *entry,
    const char *word
) {
    if (entry == NULL || word == NULL) {
        return -1;
    }

    size_t length = strlen(word);

    if (length == SIZE_MAX) {
        return -1;
    }

    char *copy = malloc(length + 1);

    if (copy == NULL) {
        return -1;
    }

    memcpy(copy, word, length + 1);

    entry->word = copy;
    entry->frequency = 1;

    return 0;
}

/*
 * Releases the dynamically allocated word owned by an entry.
 */
static void DestroyWordCount(WordCount *entry) {
    if (entry == NULL) {
        return;
    }

    free(entry->word);

    entry->word = NULL;
    entry->frequency = 0;
}

/*
 * Increments a word's frequency.
 *
 * SIZE_MAX prevents the counter from wrapping around.
 */
static int IncrementFrequency(WordCount *entry) {
    if (entry == NULL || entry->word == NULL) {
        return -1;
    }

    if (entry->frequency == SIZE_MAX) {
        fprintf(stderr, "Error: Frequency counter overflow.\n");
        return -1;
    }

    entry->frequency++;

    return 0;
}

/*
 * Displays a single word-frequency entry.
 */
static void PrintWordCount(const WordCount *entry) {
    if (entry == NULL || entry->word == NULL) {
        return;
    }

    printf("%-15s %zu\n", entry->word, entry->frequency);
}

int main(void) {
    WordCount entries[3] = {0};

    /*
     * Create three independent word-frequency entries.
     */
    if (CreateWordCount(&entries[0], "c") != 0 ||
        CreateWordCount(&entries[1], "programming") != 0 ||
        CreateWordCount(&entries[2], "pointers") != 0) {

        fprintf(stderr, "Error: Could not create word entries.\n");

        /*
         * Safe because entries were zero-initialized.
         * DestroyWordCount handles NULL pointers.
         */
        for (size_t i = 0; i < 3; i++) {
            DestroyWordCount(&entries[i]);
        }

        return EXIT_FAILURE;
    }

    /*
     * Simulate repeated occurrences.
     */
    if (IncrementFrequency(&entries[0]) != 0 ||
        IncrementFrequency(&entries[0]) != 0 ||
        IncrementFrequency(&entries[1]) != 0) {

        fprintf(stderr, "Error: Could not update frequencies.\n");

        for (size_t i = 0; i < 3; i++) {
            DestroyWordCount(&entries[i]);
        }

        return EXIT_FAILURE;
    }

    printf("%-15s %s\n", "WORD", "FREQUENCY");
    printf("-------------------------\n");

    for (size_t i = 0; i < 3; i++) {
        PrintWordCount(&entries[i]);
    }

    /*
     * Release all dynamically allocated strings.
     */
    for (size_t i = 0; i < 3; i++) {
        DestroyWordCount(&entries[i]);
    }

    return EXIT_SUCCESS;
}

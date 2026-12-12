#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define INITIAL_CAPACITY 4

typedef struct {
    char *word;
    size_t frequency;
} WordCount;

typedef struct {
    WordCount *entries;
    size_t count;
    size_t capacity;
} WordTable;

/*
 * Initializes an empty word table.
 */
static void InitializeWordTable(WordTable *table) {
    if (table == NULL) {
        return;
    }

    table->entries = NULL;
    table->count = 0;
    table->capacity = 0;
}

/*
 * Releases every allocated word and the backing array.
 */
static void DestroyWordTable(WordTable *table) {
    if (table == NULL) {
        return;
    }

    for (size_t i = 0; i < table->count; i++) {
        free(table->entries[i].word);
    }

    free(table->entries);

    InitializeWordTable(table);
}

/*
 * Ensures that the table has room for the requested number
 * of entries.
 */
static int ReserveWordTable(WordTable *table, size_t required) {
    if (table == NULL) {
        return -1;
    }

    if (required <= table->capacity) {
        return 0;
    }

    size_t new_capacity = table->capacity;

    if (new_capacity == 0) {
        new_capacity = INITIAL_CAPACITY;
    }

    while (new_capacity < required) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = required;
            break;
        }

        new_capacity *= 2;
    }

    if (new_capacity > SIZE_MAX / sizeof(*table->entries)) {
        fprintf(stderr, "Error: Word table is too large.\n");
        return -1;
    }

    WordCount *temporary = realloc(
        table->entries,
        new_capacity * sizeof(*table->entries)
    );

    if (temporary == NULL) {
        perror("realloc");
        return -1;
    }

    table->entries = temporary;
    table->capacity = new_capacity;

    return 0;
}

/*
 * Searches for an existing word.
 *
 * Returns:
 *   Pointer to the matching entry if found.
 *   NULL if the word does not exist.
 *
 * The returned pointer is only valid until the table is
 * modified in a way that may cause realloc().
 */
static WordCount *FindWord(WordTable *table, const char *word) {
    if (table == NULL || word == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < table->count; i++) {
        if (strcmp(table->entries[i].word, word) == 0) {
            return &table->entries[i];
        }
    }

    return NULL;
}

/*
 * Adds a new unique word.
 *
 * The table owns the allocated copy of the word.
 */
static int AddWord(WordTable *table, const char *word) {
    if (table == NULL || word == NULL) {
        return -1;
    }

    if (table->count == SIZE_MAX) {
        return -1;
    }

    size_t length = strlen(word);

    if (length == SIZE_MAX) {
        return -1;
    }

    char *copy = malloc(length + 1);

    if (copy == NULL) {
        perror("malloc");
        return -1;
    }

    memcpy(copy, word, length + 1);

    if (ReserveWordTable(table, table->count + 1) != 0) {
        free(copy);
        return -1;
    }

    table->entries[table->count].word = copy;
    table->entries[table->count].frequency = 1;

    table->count++;

    return 0;
}

/*
 * Counts one occurrence of a word.
 *
 * Existing words have their frequency incremented.
 * New words are inserted into the table.
 */
static int CountWord(WordTable *table, const char *word) {
    if (table == NULL || word == NULL || word[0] == '\0') {
        return -1;
    }

    WordCount *entry = FindWord(table, word);

    if (entry != NULL) {
        if (entry->frequency == SIZE_MAX) {
            fprintf(stderr, "Error: Frequency overflow for '%s'.\n",
                    word);
            return -1;
        }

        entry->frequency++;

        return 0;
    }

    return AddWord(table, word);
}

/*
 * Displays the word table.
 */
static void PrintWordTable(const WordTable *table) {
    if (table == NULL) {
        return;
    }

    printf("%-18s %s\n", "WORD", "FREQUENCY");
    printf("--------------------------------\n");

    for (size_t i = 0; i < table->count; i++) {
        printf("%-18s %zu\n",
               table->entries[i].word,
               table->entries[i].frequency);
    }

    printf("\nUnique words: %zu\n", table->count);
}

int main(void) {
    WordTable table;

    InitializeWordTable(&table);

    /*
     * These words are already normalized to lowercase.
     * Tokenization and normalization will be integrated later.
     */
    const char *words[] = {
        "c",
        "programming",
        "c",
        "pointers",
        "programming",
        "arrays",
        "c",
        "pointers",
        "memory",
        "arrays",
        "c"
    };

    const size_t word_count = sizeof(words) / sizeof(words[0]);

    for (size_t i = 0; i < word_count; i++) {
        if (CountWord(&table, words[i]) != 0) {
            fprintf(stderr, "Error: Could not count '%s'.\n",
                    words[i]);

            DestroyWordTable(&table);
            return EXIT_FAILURE;
        }
    }

    PrintWordTable(&table);

    DestroyWordTable(&table);

    return EXIT_SUCCESS;
}

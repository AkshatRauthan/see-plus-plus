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
 * Releases every word and the table's backing allocation.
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
 * Reserves enough storage for the requested number of entries.
 *
 * Existing entries remain valid after a successful realloc,
 * but pointers to entries inside the array may become invalid.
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

    /*
     * Double capacity until it can hold all required entries.
     */
    while (new_capacity < required) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = required;
            break;
        }

        new_capacity *= 2;
    }

    /*
     * Check multiplication before calculating allocation size.
     */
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
 * Adds a new unique word to the table.
 *
 * The table takes ownership of its own allocated word copy.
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

    /*
     * Reserve space before modifying the table.
     */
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
 * Displays the table's current entries and allocation state.
 */
static void PrintWordTable(const WordTable *table) {
    if (table == NULL) {
        return;
    }

    printf("%-15s %s\n", "WORD", "FREQUENCY");
    printf("-------------------------\n");

    for (size_t i = 0; i < table->count; i++) {
        printf("%-15s %zu\n",
               table->entries[i].word,
               table->entries[i].frequency);
    }

    printf("\nEntries:  %zu\n", table->count);
    printf("Capacity: %zu\n", table->capacity);
}

int main(void) {
    WordTable table;

    InitializeWordTable(&table);

    const char *words[] = {
        "c",
        "programming",
        "pointers",
        "arrays",
        "strings",
        "memory",
        "callbacks",
        "structures",
        "functions"
    };

    const size_t word_count = sizeof(words) / sizeof(words[0]);

    for (size_t i = 0; i < word_count; i++) {
        if (AddWord(&table, words[i]) != 0) {
            fprintf(stderr, "Error: Could not add word.\n");
            DestroyWordTable(&table);
            return EXIT_FAILURE;
        }
    }

    PrintWordTable(&table);

    DestroyWordTable(&table);

    return EXIT_SUCCESS;
}

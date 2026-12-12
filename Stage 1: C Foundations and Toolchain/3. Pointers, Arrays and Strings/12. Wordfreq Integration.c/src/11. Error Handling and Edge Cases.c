#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define INITIAL_CAPACITY 16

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
 * Releases every word owned by the table, then releases
 * the table's entry array.
 */
static void DestroyWordTable(WordTable *table) {
    if (table == NULL) {
        return;
    }

    for (size_t i = 0; i < table->count; i++) {
        free(table->entries[i].word);
    }

    free(table->entries);

    table->entries = NULL;
    table->count = 0;
    table->capacity = 0;
}

/*
 * Creates a separately allocated, lowercase copy of a word.
 * The caller owns the returned memory.
 */
static char *CopyNormalizedWord(const char *start, size_t length) {
    if (start == NULL || length == SIZE_MAX) {
        return NULL;
    }

    char *copy = malloc(length + 1);

    if (copy == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < length; i++) {
        copy[i] = (char)tolower((unsigned char)start[i]);
    }

    copy[length] = '\0';
    return copy;
}

/*
 * Finds an existing word.
 * Returns its index, or SIZE_MAX if it does not exist.
 */
static size_t FindWord(const WordTable *table, const char *word) {
    if (table == NULL || word == NULL) {
        return SIZE_MAX;
    }

    for (size_t i = 0; i < table->count; i++) {
        if (strcmp(table->entries[i].word, word) == 0) {
            return i;
        }
    }

    return SIZE_MAX;
}

/*
 * Adds a new word to the table.
 * The table takes ownership of the allocated word.
 */
static int AddWord(WordTable *table, char *word) {
    if (table == NULL || word == NULL) {
        return -1;
    }

    if (table->count == table->capacity) {
        size_t new_capacity;

        if (table->capacity == 0) {
            new_capacity = INITIAL_CAPACITY;
        } else {
            if (table->capacity > SIZE_MAX / 2) {
                return -1;
            }

            new_capacity = table->capacity * 2;
        }

        if (new_capacity > SIZE_MAX / sizeof(*table->entries)) {
            return -1;
        }

        WordCount *new_entries = realloc(
            table->entries,
            new_capacity * sizeof(*table->entries)
        );

        if (new_entries == NULL) {
            return -1;
        }

        table->entries = new_entries;
        table->capacity = new_capacity;
    }

    table->entries[table->count].word = word;
    table->entries[table->count].frequency = 1;
    table->count++;

    return 0;
}

/*
 * Counts a word.
 * If it already exists, increments its frequency.
 * Otherwise, stores a new allocated copy.
 */
static int CountWord(WordTable *table, const char *start, size_t length) {
    if (table == NULL || start == NULL || length == 0) {
        return -1;
    }

    char *word = CopyNormalizedWord(start, length);

    if (word == NULL) {
        return -1;
    }

    size_t index = FindWord(table, word);

    if (index != SIZE_MAX) {
        if (table->entries[index].frequency == SIZE_MAX) {
            free(word);
            return -1;
        }

        table->entries[index].frequency++;
        free(word);
        return 0;
    }

    if (AddWord(table, word) != 0) {
        free(word);
        return -1;
    }

    return 0;
}

/*
 * Tokenizes alphabetic sequences.
 * Punctuation, whitespace, and digits act as separators.
 */
static int ProcessText(WordTable *table, const char *text, size_t length) {
    if (table == NULL || (text == NULL && length != 0)) {
        return -1;
    }

    size_t position = 0;

    while (position < length) {
        while (position < length &&
               !isalpha((unsigned char)text[position])) {
            position++;
        }

        size_t start = position;

        while (position < length &&
               isalpha((unsigned char)text[position])) {
            position++;
        }

        size_t word_length = position - start;

        if (word_length > 0) {
            if (CountWord(table, text + start, word_length) != 0) {
                return -1;
            }
        }
    }

    return 0;
}

/*
 * qsort comparator:
 * - Higher frequencies first.
 * - Alphabetical order for equal frequencies.
 */
static int CompareWordCounts(const void *left, const void *right) {
    const WordCount *a = left;
    const WordCount *b = right;

    if (a->frequency > b->frequency) {
        return -1;
    }

    if (a->frequency < b->frequency) {
        return 1;
    }

    return strcmp(a->word, b->word);
}

static void PrintWordTable(const WordTable *table, size_t top_n) {
    if (table == NULL) {
        return;
    }

    size_t limit = table->count < top_n ? table->count : top_n;

    printf("\nWord frequencies\n");
    printf("----------------\n");

    for (size_t i = 0; i < limit; i++) {
        printf("%-20s %zu\n",
               table->entries[i].word,
               table->entries[i].frequency);
    }

    printf("\nUnique words: %zu\n", table->count);
}

/*
 * Reads a stream into a dynamically growing buffer.
 * The returned buffer is null-terminated.
 * The caller must free it.
 */
static char *ReadStream(FILE *stream, size_t *length) {
    if (stream == NULL || length == NULL) {
        return NULL;
    }

    size_t capacity = 1024;
    size_t used = 0;

    char *buffer = malloc(capacity);

    if (buffer == NULL) {
        return NULL;
    }

    for (;;) {
        if (used == capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                free(buffer);
                return NULL;
            }

            size_t new_capacity = capacity * 2;

            char *new_buffer = realloc(buffer, new_capacity);

            if (new_buffer == NULL) {
                free(buffer);
                return NULL;
            }

            buffer = new_buffer;
            capacity = new_capacity;
        }

        size_t available = capacity - used - 1;

        size_t bytes_read = fread(
            buffer + used,
            1,
            available,
            stream
        );

        used += bytes_read;

        if (bytes_read == 0) {
            if (ferror(stream)) {
                free(buffer);
                return NULL;
            }

            if (feof(stream)) {
                break;
            }
        }
    }

    buffer[used] = '\0';
    *length = used;

    return buffer;
}

static int RunTests(void) {
    int failures = 0;

    /*
     * Test 1: Empty input.
     */
    {
        WordTable table = {0};

        if (ProcessText(&table, "", 0) != 0 || table.count != 0) {
            printf("FAIL: Empty input\n");
            failures++;
        } else {
            printf("PASS: Empty input\n");
        }

        DestroyWordTable(&table);
    }

    /*
     * Test 2: Only punctuation, whitespace, and digits.
     */
    {
        const char text[] = "123 !!! ... 456";
        WordTable table = {0};

        if (ProcessText(&table, text, sizeof(text) - 1) != 0 ||
            table.count != 0) {
            printf("FAIL: No alphabetic words\n");
            failures++;
        } else {
            printf("PASS: No alphabetic words\n");
        }

        DestroyWordTable(&table);
    }

    /*
     * Test 3: Case normalization and repeated words.
     */
    {
        const char text[] = "C c C LANGUAGE language";
        WordTable table = {0};

        int result = ProcessText(&table, text, sizeof(text) - 1);

        size_t c_index = FindWord(&table, "c");
        size_t language_index = FindWord(&table, "language");

        if (result != 0 ||
            table.count != 2 ||
            c_index == SIZE_MAX ||
            language_index == SIZE_MAX ||
            table.entries[c_index].frequency != 3 ||
            table.entries[language_index].frequency != 2) {
            printf("FAIL: Repeated and case-varied words\n");
            failures++;
        } else {
            printf("PASS: Repeated and case-varied words\n");
        }

        DestroyWordTable(&table);
    }

    /*
     * Test 4: A long word forces dynamic word allocation.
     */
    {
        char long_word[2048];

        memset(long_word, 'A', sizeof(long_word) - 1);
        long_word[sizeof(long_word) - 1] = '\0';

        WordTable table = {0};

        int result = ProcessText(
            &table,
            long_word,
            sizeof(long_word) - 1
        );

        if (result != 0 ||
            table.count != 1 ||
            strlen(table.entries[0].word) != sizeof(long_word) - 1) {
            printf("FAIL: Long word\n");
            failures++;
        } else {
            printf("PASS: Long word\n");
        }

        DestroyWordTable(&table);
    }

    /*
     * Test 5: Many unique words force the table to grow.
     */
    {
        WordTable table = {0};
        int result = 0;

        for (size_t i = 0; i < 100; i++) {
            char word[32];

            int written = snprintf(
                word,
                sizeof(word),
                "word%zu",
                i
            );

            if (written < 0 || (size_t)written >= sizeof(word)) {
                result = -1;
                break;
            }

            if (CountWord(&table, word, strlen(word)) != 0) {
                result = -1;
                break;
            }
        }

        if (result != 0 || table.count != 100) {
            printf("FAIL: Dynamic table growth\n");
            failures++;
        } else {
            printf("PASS: Dynamic table growth\n");
        }

        DestroyWordTable(&table);
    }

    /*
     * Test 6: Sorting order.
     */
    {
        WordTable table = {0};

        if (CountWord(&table, "banana", 6) != 0 ||
            CountWord(&table, "apple", 5) != 0 ||
            CountWord(&table, "apple", 5) != 0 ||
            CountWord(&table, "cherry", 6) != 0) {
            printf("FAIL: Sorting test setup\n");
            failures++;
        } else {
            qsort(
                table.entries,
                table.count,
                sizeof(*table.entries),
                CompareWordCounts
            );

            if (strcmp(table.entries[0].word, "apple") != 0 ||
                strcmp(table.entries[1].word, "banana") != 0 ||
                strcmp(table.entries[2].word, "cherry") != 0) {
                printf("FAIL: Sorting order\n");
                failures++;
            } else {
                printf("PASS: Sorting order\n");
            }
        }

        DestroyWordTable(&table);
    }

    /*
     * Test 7: Invalid function arguments.
     */
    {
        WordTable table = {0};

        if (ProcessText(NULL, "hello", 5) == 0 ||
            CountWord(NULL, "hello", 5) == 0 ||
            FindWord(NULL, "hello") != SIZE_MAX) {
            printf("FAIL: Invalid arguments\n");
            failures++;
        } else {
            printf("PASS: Invalid arguments\n");
        }

        DestroyWordTable(&table);
    }

    printf("\nTests failed: %d\n", failures);

    return failures == 0 ? 0 : 1;
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        return RunTests() == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [FILE]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input = stdin;

    if (argc == 2) {
        input = fopen(argv[1], "rb");

        if (input == NULL) {
            fprintf(stderr, "Error opening '%s': %s\n",
                    argv[1], strerror(errno));
            return EXIT_FAILURE;
        }
    }

    size_t text_length = 0;
    char *text = ReadStream(input, &text_length);

    if (input != stdin) {
        if (fclose(input) != 0) {
            fprintf(stderr, "Error closing input file.\n");
            free(text);
            return EXIT_FAILURE;
        }
    }

    if (text == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    WordTable table = {0};

    if (ProcessText(&table, text, text_length) != 0) {
        fprintf(stderr, "Error processing input.\n");
        free(text);
        DestroyWordTable(&table);
        return EXIT_FAILURE;
    }

    free(text);

    qsort(
        table.entries,
        table.count,
        sizeof(*table.entries),
        CompareWordCounts
    );

    PrintWordTable(&table, 10);
    DestroyWordTable(&table);

    return EXIT_SUCCESS;
}

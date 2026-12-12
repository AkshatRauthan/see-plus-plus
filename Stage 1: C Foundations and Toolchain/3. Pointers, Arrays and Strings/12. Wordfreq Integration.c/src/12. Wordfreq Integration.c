
/*
 * Wordfreq
 *
 * A command-line word frequency analyzer.
 *
 * Features:
 * - Reads from a file or standard input.
 * - Splits input into alphabetic words.
 * - Converts words to lowercase.
 * - Counts word frequencies.
 * - Sorts by frequency, then alphabetically.
 * - Displays the top N words.
 *
 * Build:
 * clang -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g \
 *     "12. Wordfreq Integration.c" -o wordfreq
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define INITIAL_CAPACITY 16
#define DEFAULT_TOP_N 10

typedef struct {
    char *word;
    size_t frequency;
} WordCount;

typedef struct {
    WordCount *entries;
    size_t count;
    size_t capacity;
} WordTable;

typedef struct {
    size_t top_n;
    const char *filename;
    int show_help;
} Options;

/*
 * Prints command-line usage information.
 */
static void PrintUsage(const char *program_name) {
    printf(
        "Usage: %s [OPTIONS] [FILE]\n"
        "\n"
        "Analyze word frequencies in a text file or standard input.\n"
        "\n"
        "Options:\n"
        "  -n NUMBER   Display the top NUMBER words (default: 10)\n"
        "  -h          Display this help message\n"
        "\n"
        "Examples:\n"
        "  %s sample.txt\n"
        "  %s -n 10 sample.txt\n"
        "  cat sample.txt | %s -n 5\n",
        program_name,
        program_name,
        program_name,
        program_name
    );
}

/*
 * Parses a positive decimal integer into size_t.
 *
 * Manual parsing avoids depending on strtoumax() or
 * additional integer-conversion headers.
 *
 * Returns:
 *   0  on success
 *  -1  on invalid input or overflow
 */
static int ParseTopN(const char *text, size_t *result) {
    if (text == NULL || result == NULL || text[0] == '\0') {
        return -1;
    }

    size_t value = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }

        size_t digit = (size_t)(text[i] - '0');

        /*
         * Check before multiplication and addition.
         * This prevents size_t overflow.
         */
        if (value > (SIZE_MAX - digit) / 10) {
            return -1;
        }

        value = value * 10 + digit;
    }

    if (value == 0) {
        return -1;
    }

    *result = value;
    return 0;
}

/*
 * Parses command-line arguments.
 *
 * Supports:
 *   -n NUMBER
 *   -h
 *   FILE
 *
 * Only one input file is accepted.
 * If no file is supplied, standard input is used.
 */
static int ParseArguments(int argc, char *argv[], Options *options) {
    if (options == NULL) {
        return -1;
    }

    options->top_n = DEFAULT_TOP_N;
    options->filename = NULL;
    options->show_help = 0;

    /*
     * Reset getopt state so the parser can be reused
     * within the same process.
     */
    optind = 1;

    int option;

    while ((option = getopt(argc, argv, "n:h")) != -1) {
        switch (option) {
            case 'n':
                if (ParseTopN(optarg, &options->top_n) != 0) {
                    fprintf(
                        stderr,
                        "Error: Invalid value for -n: '%s'\n",
                        optarg
                    );

                    return -1;
                }
                break;

            case 'h':
                options->show_help = 1;
                return 0;

            case '?':
            default:
                return -1;
        }
    }

    /*
     * Read the optional positional filename.
     */
    if (optind < argc) {
        options->filename = argv[optind];
        optind++;
    }

    /*
     * Reject additional positional arguments.
     */
    if (optind < argc) {
        fprintf(stderr, "Error: Too many input files.\n");
        return -1;
    }

    return 0;
}

/*
 * Reads an entire stream into a dynamically growing buffer.
 *
 * The buffer is null-terminated, but its explicit length
 * is returned separately.
 *
 * This preserves embedded null bytes in the input.
 *
 * Returns 0 on success and -1 on failure.
 * The caller owns the returned buffer.
 */
static int ReadStream(FILE *stream, char **result, size_t *length) {
    if (stream == NULL || result == NULL || length == NULL) {
        return -1;
    }

    *result = NULL;
    *length = 0;

    size_t capacity = 1024;
    size_t used = 0;

    char *buffer = malloc(capacity);

    if (buffer == NULL) {
        return -1;
    }

    for (;;) {
        /*
         * Reserve one byte for the terminating null character.
         */
        if (used == capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                free(buffer);
                return -1;
            }

            size_t new_capacity = capacity * 2;

            char *new_buffer = realloc(buffer, new_capacity);

            if (new_buffer == NULL) {
                free(buffer);
                return -1;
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

        if (bytes_read < available) {
            if (ferror(stream)) {
                free(buffer);
                return -1;
            }

            if (feof(stream)) {
                break;
            }
        }
    }

    buffer[used] = '\0';

    *result = buffer;
    *length = used;

    return 0;
}

/*
 * Releases every allocated word and the entry array.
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
 * Finds a word in the table.
 *
 * Returns its index or SIZE_MAX if it does not exist.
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
 * Creates a lowercase, null-terminated copy of a word.
 */
static char *CopyNormalizedWord(const char *start, size_t length) {
    if (start == NULL || length == SIZE_MAX) {
        return NULL;
    }

    char *word = malloc(length + 1);

    if (word == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < length; i++) {
        word[i] = (char)tolower((unsigned char)start[i]);
    }

    word[length] = '\0';

    return word;
}

/*
 * Adds an already allocated word to the table.
 *
 * Ownership transfers to the table only on success.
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
 * Adds one occurrence of a word to the frequency table.
 */
static int CountWord(
    WordTable *table,
    const char *start,
    size_t length
) {
    if (table == NULL || start == NULL || length == 0) {
        return -1;
    }

    char *word = CopyNormalizedWord(start, length);

    if (word == NULL) {
        return -1;
    }

    size_t index = FindWord(table, word);

    /*
     * Existing word: increment its frequency.
     */
    if (index != SIZE_MAX) {
        if (table->entries[index].frequency == SIZE_MAX) {
            free(word);
            return -1;
        }

        table->entries[index].frequency++;

        free(word);
        return 0;
    }

    /*
     * New word: transfer ownership to the table.
     */
    if (AddWord(table, word) != 0) {
        free(word);
        return -1;
    }

    return 0;
}

/*
 * Tokenizes alphabetic sequences and counts each word.
 *
 * Punctuation, whitespace, digits, and null bytes
 * act as separators.
 */
static int ProcessText(
    WordTable *table,
    const char *text,
    size_t length,
    size_t *total_words
) {
    if (table == NULL ||
        total_words == NULL ||
        (text == NULL && length != 0)) {
        return -1;
    }

    *total_words = 0;

    size_t position = 0;

    while (position < length) {
        /*
         * Skip characters that cannot start a word.
         */
        while (position < length &&
               !isalpha((unsigned char)text[position])) {
            position++;
        }

        size_t start = position;

        /*
         * Find the end of the current alphabetic sequence.
         */
        while (position < length &&
               isalpha((unsigned char)text[position])) {
            position++;
        }

        size_t word_length = position - start;

        if (word_length == 0) {
            continue;
        }

        /*
         * Check total word count before incrementing.
         */
        if (*total_words == SIZE_MAX) {
            return -1;
        }

        if (CountWord(table, text + start, word_length) != 0) {
            return -1;
        }

        (*total_words)++;
    }

    return 0;
}

/*
 * qsort comparator:
 * 1. Higher frequency comes first.
 * 2. Alphabetical order breaks frequency ties.
 *
 * Avoid subtracting frequencies because size_t is unsigned
 * and subtraction can overflow.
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

/*
 * Displays the top N entries.
 *
 * Percentages are calculated against the total number
 * of alphabetic words in the input.
 */
static void PrintResults(
    const WordTable *table,
    size_t total_words,
    size_t top_n
) {
    if (table == NULL) {
        return;
    }

    size_t limit = table->count < top_n ? table->count : top_n;

    printf("\nWord frequencies\n");
    printf("================\n");

    if (table->count == 0) {
        printf("No words found.\n");
    } else {
        printf("%-24s %12s %12s\n", "WORD", "FREQUENCY", "PERCENT");
        printf("----------------------------------------------------\n");

        for (size_t i = 0; i < limit; i++) {
            double percentage = 0.0;

            if (total_words != 0) {
                percentage =
                    ((double)table->entries[i].frequency /
                     (double)total_words) * 100.0;
            }

            printf(
                "%-24s %12zu %11.2f%%\n",
                table->entries[i].word,
                table->entries[i].frequency,
                percentage
            );
        }
    }

    printf("\nTotal words:  %zu\n", total_words);
    printf("Unique words: %zu\n", table->count);
    printf("Displayed:    %zu\n", limit);
}

/*
 * Opens the requested file or selects standard input.
 */
static FILE *OpenInput(const char *filename) {
    if (filename == NULL) {
        return stdin;
    }

    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        fprintf(
            stderr,
            "Error: Cannot open '%s'.\n",
            filename
        );
    }

    return file;
}

/*
 * Main application workflow.
 */
int main(int argc, char *argv[]) {
    Options options;

    /*
     * Parse command-line arguments.
     */
    if (ParseArguments(argc, argv, &options) != 0) {
        PrintUsage(argv[0]);
        return EXIT_FAILURE;
    }

    if (options.show_help) {
        PrintUsage(argv[0]);
        return EXIT_SUCCESS;
    }

    /*
     * Open the input source.
     */
    FILE *input = OpenInput(options.filename);

    if (input == NULL) {
        return EXIT_FAILURE;
    }

    /*
     * Read the complete input.
     */
    char *text = NULL;
    size_t text_length = 0;

    if (ReadStream(input, &text, &text_length) != 0) {
        fprintf(stderr, "Error: Failed to read input.\n");

        if (input != stdin) {
            fclose(input);
        }

        return EXIT_FAILURE;
    }

    /*
     * Close files opened by this application.
     * Do not close standard input.
     */
    if (input != stdin) {
        if (fclose(input) != 0) {
            fprintf(stderr, "Error: Failed to close input file.\n");
            free(text);
            return EXIT_FAILURE;
        }
    }

    /*
     * Initialize the frequency table.
     */
    WordTable table = {0};
    size_t total_words = 0;

    /*
     * Tokenize, normalize, and count words.
     */
    if (ProcessText(
            &table,
            text,
            text_length,
            &total_words
        ) != 0) {
        fprintf(stderr, "Error: Failed to process input.\n");

        free(text);
        DestroyWordTable(&table);

        return EXIT_FAILURE;
    }

    /*
     * The input buffer is no longer needed.
     */
    free(text);

    /*
     * Sort the frequency table.
     */
    qsort(
        table.entries,
        table.count,
        sizeof(*table.entries),
        CompareWordCounts
    );

    /*
     * Display the requested number of results.
     */
    PrintResults(
        &table,
        total_words,
        options.top_n
    );

    /*
     * Release all dynamically allocated memory.
     */
    DestroyWordTable(&table);

    return EXIT_SUCCESS;
}

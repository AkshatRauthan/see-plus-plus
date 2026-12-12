#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

#define INITIAL_CAPACITY 16

/*
 * Reads an entire stream into a dynamically allocated string.
 *
 * Returns:
 *   0  - Success
 *  -1  - Input or allocation error
 *
 * On success, *buffer contains a null-terminated string
 * and *length contains the number of bytes read.
 */
static int ReadText(FILE *input, char **buffer, size_t *length) {
    size_t capacity = INITIAL_CAPACITY;
    size_t used = 0;

    char *memory;

    if (input == NULL || buffer == NULL || length == NULL) {
        return -1;
    }

    memory = malloc(capacity);

    if (memory == NULL) {
        perror("malloc");
        return -1;
    }

    for (;;) {
        int character = fgetc(input);

        if (character == EOF) {
            if (ferror(input)) {
                perror("fgetc");
                free(memory);
                return -1;
            }

            break;
        }

        /*
         * Reserve one byte for the null terminator.
         * Grow the buffer when no space remains.
         */
        if (used >= capacity - 1) {
            /*
             * Prevent multiplication overflow before doubling.
             */
            if (capacity > SIZE_MAX / 2) {
                fprintf(stderr, "Error: Input is too large.\n");
                free(memory);
                return -1;
            }

            size_t new_capacity = capacity * 2;

            char *temporary = realloc(memory, new_capacity);

            if (temporary == NULL) {
                perror("realloc");
                free(memory);
                return -1;
            }

            /*
             * Update the original pointer only after realloc succeeds.
             */
            memory = temporary;
            capacity = new_capacity;
        }

        memory[used++] = (char)(unsigned char)character;
    }

    memory[used] = '\0';

    *buffer = memory;
    *length = used;

    return 0;
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    char *text = NULL;
    size_t length = 0;
    int close_input = 0;

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [filename]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        input = fopen(argv[1], "rb");

        if (input == NULL) {
            perror("fopen");
            return EXIT_FAILURE;
        }

        close_input = 1;
    }

    if (ReadText(input, &text, &length) != 0) {
        if (close_input) {
            fclose(input);
        }

        return EXIT_FAILURE;
    }

    if (close_input && fclose(input) == EOF) {
        perror("fclose");
        free(text);
        return EXIT_FAILURE;
    }

    printf("Input successfully stored.\n");
    printf("Bytes read: %zu\n", length);
    printf("Buffer contents:\n");

    /*
     * fwrite uses the explicit length rather than relying on
     * string functions. This also handles embedded null bytes.
     */
    if (length > 0 && fwrite(text, 1, length, stdout) != length) {
        perror("fwrite");
        free(text);
        return EXIT_FAILURE;
    }

    putchar('\n');

    free(text);

    return EXIT_SUCCESS;
}

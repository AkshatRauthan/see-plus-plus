#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/*
 * Reads a file character by character and counts its bytes.
 *
 * This first exercise focuses on reliable input handling.
 * Later exercises will store the text, tokenize it, and count words.
 */
static int ReadInput(FILE *input, size_t *byte_count) {
    size_t count = 0;
    int character;

    if (input == NULL || byte_count == NULL) {
        return -1;
    }

    while ((character = fgetc(input)) != EOF) {
        /*
         * Prevent size_t from wrapping around.
         * This is practically unlikely, but checking makes
         * the counting logic robust.
         */
        if (count == SIZE_MAX) {
            fprintf(stderr, "Error: Input is too large.\n");
            return -1;
        }

        count++;
    }

    /*
     * EOF can indicate either normal end-of-file or an I/O error.
     * Always check ferror() to distinguish the two.
     */
    if (ferror(input)) {
        perror("Error reading input");
        return -1;
    }

    *byte_count = count;

    return 0;
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    size_t byte_count = 0;
    int close_input = 0;

    /*
     * No filename means read from standard input.
     * A filename means open that file for reading.
     */
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [filename]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        input = fopen(argv[1], "rb");

        if (input == NULL) {
            perror("Error opening file");
            return EXIT_FAILURE;
        }

        close_input = 1;
    }

    if (ReadInput(input, &byte_count) != 0) {
        if (close_input) {
            fclose(input);
        }

        return EXIT_FAILURE;
    }

    /*
     * Close only files opened by this program.
     * stdin belongs to the C runtime.
     */
    if (close_input && fclose(input) == EOF) {
        perror("Error closing file");
        return EXIT_FAILURE;
    }

    printf("Input successfully read.\n");
    printf("Total bytes: %zu\n", byte_count);

    return EXIT_SUCCESS;
}

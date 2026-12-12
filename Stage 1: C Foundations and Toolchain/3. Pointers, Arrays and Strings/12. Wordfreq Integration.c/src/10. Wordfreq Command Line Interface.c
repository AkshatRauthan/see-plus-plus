#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>

typedef struct {
    size_t top_n;
    const char *filename;
    int show_help;
} Options;

/*
 * Displays command-line usage information.
 */
static void PrintUsage(const char *program_name) {
    printf(
        "Usage: %s [OPTIONS] [FILE]\n"
        "\n"
        "Analyze word frequencies in a text file or standard input.\n"
        "\n"
        "Options:\n"
        "  -n NUMBER   Display the top NUMBER words\n"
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
 * Parses a positive decimal number into size_t.
 *
 * Returns:
 *   0  - Success
 *  -1  - Invalid input
 */
static int ParseTopN(const char *text, size_t *result) {
    if (text == NULL || result == NULL || text[0] == '\0') {
        return -1;
    }

    /*
     * Reject negative numbers explicitly.
     * strtoumax() accepts a leading minus sign, so it needs
     * additional validation for this CLI option.
     */
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }
    }

    errno = 0;

    char *end = NULL;
    uintmax_t value = strtoumax(text, &end, 10);

    if (errno == ERANGE || end == text || *end != '\0') {
        return -1;
    }

    if (value == 0 || value > SIZE_MAX) {
        return -1;
    }

    *result = (size_t)value;

    return 0;
}

/*
 * Parses command-line arguments.
 *
 * Returns:
 *   0  - Success
 *  -1  - Invalid arguments
 */
static int ParseArguments(
    int argc,
    char *argv[],
    Options *options
) {
    if (options == NULL) {
        return -1;
    }

    options->top_n = 10;
    options->filename = NULL;
    options->show_help = 0;

    /*
     * Reset getopt's global index so this parser can be reused.
     * This is appropriate for the Linux/POSIX environment.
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
     * getopt() has finished processing options.
     * Remaining arguments are positional arguments.
     */
    if (optind < argc) {
        options->filename = argv[optind];
        optind++;
    }

    /*
     * This program accepts at most one input filename.
     */
    if (optind < argc) {
        fprintf(stderr, "Error: Too many input files.\n");
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    Options options;

    if (ParseArguments(argc, argv, &options) != 0) {
        PrintUsage(argv[0]);
        return EXIT_FAILURE;
    }

    if (options.show_help) {
        PrintUsage(argv[0]);
        return EXIT_SUCCESS;
    }

    printf("Wordfreq command-line configuration\n");
    printf("------------------------------------\n");

    printf("Top N:   %zu\n", options.top_n);

    if (options.filename != NULL) {
        printf("Input:   %s\n", options.filename);
    } else {
        printf("Input:   standard input\n");
    }

    return EXIT_SUCCESS;
}

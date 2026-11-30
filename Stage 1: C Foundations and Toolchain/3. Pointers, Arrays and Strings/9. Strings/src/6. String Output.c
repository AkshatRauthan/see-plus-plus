#include <stdio.h>

int main(void) {
    char first[] = "Hello";
    char second[] = "World";
    char message[] = "Learning C Strings";
    char multiline[] = "First line\nSecond line\nThird line";

    // --------------------------------------------------
    // 1. printf() - formatted string output
    // --------------------------------------------------

    // %s prints a null-terminated string.
    // printf does not automatically append a newline.
    printf("%s\n", first);

    // Multiple strings can be formatted in a single call.
    printf("%s %s!\n", first, second);

    // Strings can be embedded into a larger formatted message.
    printf("Message: %s\n", message);

    // --------------------------------------------------
    // 2. puts() - string output with automatic newline
    // --------------------------------------------------

    // puts prints the string followed by a newline.
    puts(first);
    puts(second);

    // Even if the string contains newline characters,
    // puts appends one additional newline at the end.
    puts(multiline);

    // --------------------------------------------------
    // 3. fputs() - string output to a specified stream
    // --------------------------------------------------

    // fputs writes the string to stdout.
    // Unlike puts(), it does not append a newline.
    fputs(first, stdout);
    fputs(" ", stdout);
    fputs(second, stdout);
    fputs("!\n", stdout);

    // fputs can also write to stderr.
    fputs("This message is written to stderr.\n", stderr);

    // --------------------------------------------------
    // 4. Output without automatic newline
    // --------------------------------------------------

    // These outputs remain on the same line because
    // neither printf nor fputs adds a newline automatically.
    printf("C ");
    printf("Programming ");
    fputs("Language", stdout);

    // Explicitly add a newline when needed.
    putchar('\n');

    return 0;
}

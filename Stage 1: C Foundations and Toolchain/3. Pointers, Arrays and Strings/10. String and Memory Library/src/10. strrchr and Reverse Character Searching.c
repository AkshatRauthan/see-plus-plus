#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Manually implements strrchr().
// Returns a pointer to the last matching character,
// or NULL if the character is not found.
char *MyStrrchr(const char *string, int character) {
    unsigned char target = (unsigned char)character;
    const char *last_match = NULL;

    // Traverse the entire string instead of stopping
    // at the first occurrence.
    while (*string != '\0') {
        if ((unsigned char)*string == target) {
            last_match = string;
        }

        string++;
    }

    // The null terminator is also searchable.
    if (target == '\0') {
        return (char *)string;
    }

    return (char *)last_match;
}

int main(void) {
    char text[] = "Hello World";

    // 1. Find the last occurrence of 'o'.
    char *result = strrchr(text, 'o');

    if (result != NULL) {
        printf("1. Last occurrence: %s\n", result);
        printf("   Character: %c\n", *result);
        printf("   Index: %td\n", result - text);
    }

    // 2. Find a character that occurs only once.
    result = strrchr(text, 'H');

    if (result != NULL) {
        printf("2. Character found: %s\n", result);
    }

    // 3. Find the last character.
    result = strrchr(text, 'd');

    if (result != NULL) {
        printf("3. Last character: %c\n", *result);
    }

    // 4. Character not found.
    result = strrchr(text, 'z');

    if (result == NULL) {
        printf("4. Character not found\n");
    }

    // 5. Find the last space.
    result = strrchr(text, ' ');

    if (result != NULL) {
        printf("5. Text after last space: %s\n", result);
    }

    // 6. Search for the null terminator.
    result = strrchr(text, '\0');

    if (result != NULL) {
        printf("6. Null terminator index: %td\n",
               result - text);
    }

    // 7. Compare strchr() and strrchr().
    char repeated[] = "banana";

    char *first = strchr(repeated, 'a');
    char *last = strrchr(repeated, 'a');

    printf("7. First occurrence index: %td\n",
           first - repeated);

    printf("   Last occurrence index: %td\n",
           last - repeated);

    // 8. Modify the character at the returned position.
    char message[] = "one-two-three";

    result = strrchr(message, '-');

    if (result != NULL) {
        *result = '/';
    }

    printf("8. Modified string: %s\n", message);

    // 9. Find the last occurrence of a character in a filename.
    char filename[] = "archive.backup.tar";

    result = strrchr(filename, '.');

    if (result != NULL) {
        printf("9. Last extension: %s\n", result);
    }

    // 10. Manual implementation.
    result = MyStrrchr(text, 'o');

    if (result != NULL) {
        printf("10. Manual search: %s\n", result);
        printf("    Index: %td\n", result - text);
    }

    // 11. Search for a character in an empty string.
    result = strrchr("", 'x');

    if (result == NULL) {
        printf("11. Character absent from empty string\n");
    }

    // 12. Search for the terminator in an empty string.
    result = strrchr("", '\0');

    if (result != NULL) {
        printf("12. Empty string terminator found\n");
    }

    /*
    // DANGEROUS EXAMPLE — do not execute:

    const char *literal = "banana";

    char *found = strrchr(literal, 'a');

    *found = 'A';

    // String literals must not be modified.
    //
    // RESULT:
    // Undefined behavior. It may cause a segmentation fault,
    // trigger a memory protection fault, or appear to work.
    //
    // Use const char * when searching a string literal.
    */

    return 0;
}

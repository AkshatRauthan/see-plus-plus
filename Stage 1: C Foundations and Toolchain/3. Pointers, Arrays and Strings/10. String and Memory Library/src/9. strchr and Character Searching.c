#include <stdio.h>
#include <string.h>

// Manually implements strchr().
// Returns a pointer to the first matching character,
// or NULL if the character is not found.
char *MyStrchr(const char *string, int character) {
    unsigned char target = (unsigned char)character;

    while (*string != '\0') {
        if ((unsigned char)*string == target) {
            // Cast removes const because this demonstration
            // returns a mutable pointer for a mutable input.
            return (char *)string;
        }

        string++;
    }

    // strchr() also considers the terminating null character.
    if (target == '\0') {
        return (char *)string;
    }

    return NULL;
}

int main(void) {
    char text[] = "Hello World";

    // 1. Find the first occurrence of a character.
    char *result = strchr(text, 'o');

    if (result != NULL) {
        printf("1. First occurrence: %s\n", result);
        printf("   Character: %c\n", *result);
    }

    // 2. Find a character near the beginning.
    result = strchr(text, 'H');

    if (result != NULL) {
        printf("2. Beginning character: %s\n", result);
    }

    // 3. Find the last character.
    result = strchr(text, 'd');

    if (result != NULL) {
        printf("3. Last character: %s\n", result);
    }

    // 4. Character not found.
    result = strchr(text, 'z');

    if (result == NULL) {
        printf("4. Character not found\n");
    }

    // 5. Search for a space.
    result = strchr(text, ' ');

    if (result != NULL) {
        printf("5. Text after space: %s\n", result);
    }

    // 6. Search for the null terminator.
    result = strchr(text, '\0');

    if (result != NULL) {
        printf("6. Null terminator found at index: %td\n",
               result - text);
    }

    // 7. Search an empty string.
    result = strchr("", 'A');

    if (result == NULL) {
        printf("7. Character absent from empty string\n");
    }

    // 8. Search for the null terminator in an empty string.
    result = strchr("", '\0');

    if (result != NULL) {
        printf("8. Empty string terminator found\n");
    }

    // 9. Use the returned pointer to modify the original string.
    char message[] = "Hello World";

    result = strchr(message, 'W');

    if (result != NULL) {
        *result = 'w';
    }

    printf("9. Modified string: %s\n", message);

    // 10. Find a character and calculate its position.
    result = strchr(text, 'W');

    if (result != NULL) {
        printf("10. Position of W: %td\n", result - text);
    }

    // 11. Manual implementation.
    result = MyStrchr(text, 'o');

    if (result != NULL) {
        printf("11. Manual search: %s\n", result);
    }

    // 12. Search for a character that appears multiple times.
    char repeated[] = "banana";

    result = strchr(repeated, 'a');

    if (result != NULL) {
        printf("12. First a in banana: %s\n", result);
        printf("    Index: %td\n", result - repeated);
    }

    /*
    // DANGEROUS EXAMPLE — do not execute:

    const char *constant_text = "Hello";
    char *found = strchr(constant_text, 'H');

    *found = 'h';

    // strchr() can return a pointer into the original string.
    // String literals must not be modified.
    //
    // RESULT:
    // Undefined behavior. It may crash with a segmentation fault,
    // trigger a protection fault, or appear to work.
    //
    // The correct declaration for searching a string literal is:
    // const char *found = strchr(constant_text, 'H');
    */

    return 0;
}

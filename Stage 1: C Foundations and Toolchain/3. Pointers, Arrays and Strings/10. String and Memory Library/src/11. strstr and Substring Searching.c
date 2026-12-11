#include <stdio.h>
#include <string.h>

// Manually implements strstr().
// Returns a pointer to the first occurrence of the substring,
// or NULL if the substring is not found.
char *MyStrstr(const char *string, const char *substring) {
    // An empty substring matches at the beginning.
    if (*substring == '\0') {
        return (char *)string;
    }

    while (*string != '\0') {
        const char *text_position = string;
        const char *pattern_position = substring;

        // Compare characters while both sequences match.
        while (*text_position != '\0' &&
               *pattern_position != '\0' &&
               *text_position == *pattern_position) {
            text_position++;
            pattern_position++;
        }

        // The entire substring was matched.
        if (*pattern_position == '\0') {
            return (char *)string;
        }

        string++;
    }

    return NULL;
}

int main(void) {
    char text[] = "C Programming Language";

    // 1. Find a substring.
    char *result = strstr(text, "Programming");

    if (result != NULL) {
        printf("1. Substring found: %s\n", result);
    }

    // 2. Find a substring at the beginning.
    result = strstr(text, "C");

    if (result != NULL) {
        printf("2. Beginning match: %s\n", result);
    }

    // 3. Find a substring near the end.
    result = strstr(text, "Language");

    if (result != NULL) {
        printf("3. Ending match: %s\n", result);
    }

    // 4. Substring not found.
    result = strstr(text, "Python");

    if (result == NULL) {
        printf("4. Substring not found\n");
    }

    // 5. Find the first occurrence when multiple matches exist.
    char repeated[] = "one two one two";

    result = strstr(repeated, "one");

    if (result != NULL) {
        printf("5. First occurrence: %s\n", result);
        printf("   Index: %td\n", result - repeated);
    }

    // 6. Search for a substring containing spaces.
    result = strstr(text, "Programming Language");

    if (result != NULL) {
        printf("6. Multiword match: %s\n", result);
    }

    // 7. Search using an empty substring.
    result = strstr(text, "");

    if (result != NULL) {
        printf("7. Empty substring matches: %s\n", result);
    }

    // 8. Search inside an empty string.
    result = strstr("", "C");

    if (result == NULL) {
        printf("8. No match in empty string\n");
    }

    // 9. Empty string searched for an empty substring.
    result = strstr("", "");

    if (result != NULL) {
        printf("9. Empty substring matches empty string\n");
    }

    // 10. Modify the original string using the returned pointer.
    char message[] = "Hello World";

    result = strstr(message, "World");

    if (result != NULL) {
        result[0] = 'w';
    }

    printf("10. Modified string: %s\n", message);

    // 11. Calculate the substring's starting position.
    char sentence[] = "Learn C programming";

    result = strstr(sentence, "programming");

    if (result != NULL) {
        printf("11. Substring index: %td\n",
               result - sentence);
    }

    // 12. Manual implementation.
    result = MyStrstr(text, "Programming");

    if (result != NULL) {
        printf("12. Manual search: %s\n", result);
    }

    // 13. Case-sensitive searching.
    result = strstr(text, "programming");

    if (result == NULL) {
        printf("13. Case-sensitive: no match\n");
    }

    /*
    // DANGEROUS EXAMPLE — do not execute:

    const char *literal = "Hello World";

    char *found = strstr(literal, "World");

    found[0] = 'w';

    // strstr() returns a pointer into the original string.
    // String literals must not be modified.
    //
    // RESULT:
    // Undefined behavior. It may crash, trigger a memory
    // protection fault, or appear to work.
    //
    // Use const char * for pointers into string literals.
    */

    return 0;
}

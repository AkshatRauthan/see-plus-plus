#include <stdio.h>
#include <string.h>

int main(void) {
    char text[] = "C programming is fun and programming is powerful";

    // --------------------------------------------------
    // 1. Search for a character using strchr()
    // --------------------------------------------------

    // strchr returns a pointer to the first occurrence
    // of the requested character in the string.
    char *firstOccurrence = strchr(text, 'p');

    if (firstOccurrence != NULL) {
        printf("First 'p': %s\n", firstOccurrence);
        printf("Position: %td\n", firstOccurrence - text);
    }

    // --------------------------------------------------
    // 2. Search for the last occurrence using strrchr()
    // --------------------------------------------------

    // strrchr searches from the end of the string
    // and returns the last occurrence of the character.
    char *lastOccurrence = strrchr(text, 'p');

    if (lastOccurrence != NULL) {
        printf("Last 'p': %s\n", lastOccurrence);
        printf("Position: %td\n", lastOccurrence - text);
    }

    // --------------------------------------------------
    // 3. Search for a substring using strstr()
    // --------------------------------------------------

    // strstr finds the first occurrence of a substring.
    char *substring = strstr(text, "programming");

    if (substring != NULL) {
        printf("Substring found: %s\n", substring);
        printf("Position: %td\n", substring - text);
    }

    // --------------------------------------------------
    // 4. Search for a missing character
    // --------------------------------------------------

    char *missingCharacter = strchr(text, 'z');

    // NULL means the character was not found.
    if (missingCharacter == NULL) {
        printf("'z' was not found\n");
    }

    // --------------------------------------------------
    // 5. Search for a missing substring
    // --------------------------------------------------

    char *missingSubstring = strstr(text, "Java");

    if (missingSubstring == NULL) {
        printf("\"Java\" was not found\n");
    }

    // --------------------------------------------------
    // 6. Search for the terminating null character
    // --------------------------------------------------

    // strchr can also find '\0'.
    char *terminator = strchr(text, '\0');

    if (terminator != NULL) {
        printf("Null terminator position: %td\n",
               terminator - text);
    }

    // --------------------------------------------------
    // 7. Manual character searching
    // --------------------------------------------------

    char target = 'f';
    size_t index = 0;

    // Walk through the string until the character is found
    // or the null terminator is reached.
    while (text[index] != '\0' && text[index] != target) {
        index++;
    }

    if (text[index] == target) {
        printf("Manual search: '%c' at index %zu\n",
               target, index);
    } else {
        printf("Manual search: '%c' not found\n", target);
    }

    // --------------------------------------------------
    // 8. Count occurrences of a character
    // --------------------------------------------------

    char countTarget = 'o';
    size_t count = 0;

    // Count every occurrence of the target character.
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == countTarget) {
            count++;
        }
    }

    printf("Occurrences of '%c': %zu\n", countTarget, count);

    // --------------------------------------------------
    // 9. Search starting from a specific position
    // --------------------------------------------------

    // Passing text + 5 searches from index 5 onward.
    char *searchFromPosition = strchr(text + 5, 'p');

    if (searchFromPosition != NULL) {
        printf("Search from index 5: %td\n",
               searchFromPosition - text);
    }

    return 0;
}

#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. String initialization and capacity
    // --------------------------------------------------

    char language[30] = "C Programming";

    // strlen measures the logical string length.
    // sizeof measures the entire allocated array.
    printf("String: %s\n", language);
    printf("Length: %zu\n", strlen(language));
    printf("Capacity: %zu bytes\n", sizeof language);

    // --------------------------------------------------
    // 2. String copying
    // --------------------------------------------------

    char copied[30];

    // Destination must have enough space for the source
    // including its null terminator.
    strcpy(copied, language);

    printf("Copied string: %s\n", copied);

    // --------------------------------------------------
    // 3. String concatenation
    // --------------------------------------------------

    char message[50] = "Learning ";

    // Append the copied string to the existing message.
    strcat(message, copied);

    printf("Combined: %s\n", message);

    // --------------------------------------------------
    // 4. String comparison
    // --------------------------------------------------

    char expected[] = "C Programming";

    // strcmp returns zero when strings are identical.
    if (strcmp(language, expected) == 0) {
        printf("Comparison: Strings match\n");
    } else {
        printf("Comparison: Strings differ\n");
    }

    // --------------------------------------------------
    // 5. String searching
    // --------------------------------------------------

    char *found = strstr(language, "Program");

    if (found != NULL) {
        printf("Search result: %s\n", found);
        printf("Search position: %td\n", found - language);
    }

    // --------------------------------------------------
    // 6. String traversal using pointers
    // --------------------------------------------------

    size_t characterCount = 0;
    char *ptr = language;

    // Traverse until the null terminator is reached.
    while (*ptr != '\0') {
        characterCount++;
        ptr++;
    }

    printf("Traversed characters: %zu\n", characterCount);

    // --------------------------------------------------
    // 7. String modification
    // --------------------------------------------------

    char mutableString[] = "hello";

    // Modify the first character in the mutable array.
    mutableString[0] = 'H';

    printf("Modified: %s\n", mutableString);

    // --------------------------------------------------
    // 8. String parsing
    // --------------------------------------------------

    char data[] = "name=John;age=25";
    char *token = strtok(data, ";");

    // strtok splits the string at semicolons.
    // It modifies the original array.
    while (token != NULL) {
        printf("Field: %s\n", token);
        token = strtok(NULL, ";");
    }

    // --------------------------------------------------
    // 9. Array of strings
    // --------------------------------------------------

    char fruits[3][20] = {
        "Apple",
        "Banana",
        "Orange"
    };

    // Each row is an independent mutable string.
    for (size_t i = 0; i < 3; i++) {
        printf("Fruit %zu: %s\n", i + 1, fruits[i]);
    }

    // --------------------------------------------------
    // 10. Safe bounded input
    // --------------------------------------------------

    char name[20];

    printf("Enter your name: ");

    // Read at most 19 characters, leaving space for '\0'.
    if (fgets(name, sizeof name, stdin) != NULL) {
        // Remove the newline if it was captured.
        name[strcspn(name, "\n")] = '\0';

        printf("Name: %s\n", name);
        printf("Name length: %zu\n", strlen(name));
    }

    // --------------------------------------------------
    // 11. Demonstrating string capacity management
    // --------------------------------------------------

    char buffer[20] = "C";

    const char *addition = " Language";

    // Calculate how much space is required before appending.
    size_t currentLength = strlen(buffer);
    size_t additionLength = strlen(addition);
    size_t capacity = sizeof buffer;

    if (currentLength + additionLength + 1 <= capacity) {
        // Enough room exists for the new text and '\0'.
        strcat(buffer, addition);
        printf("Appended safely: %s\n", buffer);
    } else {
        printf("Insufficient buffer capacity\n");
    }

    return 0;
}

#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Manual string concatenation
    // --------------------------------------------------

    char first[] = "Hello";
    char second[] = " World";
    char combined[50];

    // Copy the first string into the destination.
    strcpy(combined, first);

    // Find the end of the first string and append
    // the second string character by character.
    size_t i = strlen(combined);
    size_t j = 0;

    while (second[j] != '\0') {
        combined[i] = second[j];
        i++;
        j++;
    }

    // Terminate the resulting string.
    combined[i] = '\0';

    printf("Manual concatenation: %s\n", combined);

    // --------------------------------------------------
    // 2. Concatenation using strcat()
    // --------------------------------------------------

    char greeting[50] = "Hello";

    // strcat finds the existing null terminator,
    // then appends the source string over that position.
    strcat(greeting, " World");

    printf("Using strcat: %s\n", greeting);

    // --------------------------------------------------
    // 3. Multiple concatenations
    // --------------------------------------------------

    char sentence[100] = "C";

    strcat(sentence, " is");
    strcat(sentence, " a");
    strcat(sentence, " powerful");
    strcat(sentence, " language.");

    printf("Multiple appends: %s\n", sentence);

    // --------------------------------------------------
    // 4. Concatenating with a separator
    // --------------------------------------------------

    char fullName[50] = "John";

    // Append a space, followed by the last name.
    strcat(fullName, " ");
    strcat(fullName, "Doe");

    printf("Full name: %s\n", fullName);

    // --------------------------------------------------
    // 5. Using strncat()
    // --------------------------------------------------

    char limited[30] = "Hello";

    // Append at most 3 characters from the source.
    // The destination must still have enough capacity
    // for its existing string + appended chars + '\0'.
    strncat(limited, " World", 3);

    printf("Limited concatenation: %s\n", limited);

    // --------------------------------------------------
    // 6. Demonstrating insufficient capacity
    // --------------------------------------------------

    char smallBuffer[8] = "Hello";

    // "Hello World" needs 12 bytes including '\0'.
    // smallBuffer only has 8 bytes.
    //
    // This compiles but causes a buffer overflow (UB).
    // It may corrupt memory, crash, or appear to work.
    //
    // strcat(smallBuffer, " World");

    // --------------------------------------------------
    // 7. Concatenating an empty string
    // --------------------------------------------------

    char unchanged[20] = "Hello";

    // Appending an empty string changes nothing.
    strcat(unchanged, "");

    printf("Appending empty string: %s\n", unchanged);

    // --------------------------------------------------
    // 8. Concatenation with remaining capacity
    // --------------------------------------------------

    char buffer[20] = "C Programming";
    size_t currentLength = strlen(buffer);
    size_t capacity = sizeof buffer;

    printf("Buffer content: %s\n", buffer);
    printf("Current length: %zu\n", currentLength);
    printf("Buffer capacity: %zu bytes\n", capacity);
    printf("Remaining capacity: %zu bytes\n",
           capacity - currentLength - 1);

    return 0;
}

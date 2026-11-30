#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Modifying individual characters
    // --------------------------------------------------

    char greeting[] = "Hello";

    // Character arrays initialized from string literals
    // are mutable, so individual characters can be changed.
    greeting[0] = 'J';
    greeting[4] = '!';

    printf("Modified greeting: %s\n", greeting);

    // --------------------------------------------------
    // 2. Replacing a character throughout a string
    // --------------------------------------------------

    char word[] = "banana";

    // Replace every occurrence of 'a' with 'o'.
    for (size_t i = 0; word[i] != '\0'; i++) {
        if (word[i] == 'a') {
            word[i] = 'o';
        }
    }

    printf("Replaced word: %s\n", word);

    // --------------------------------------------------
    // 3. Converting lowercase to uppercase manually
    // --------------------------------------------------

    char lowercase[] = "hello c";

    // ASCII lowercase letters differ from uppercase
    // letters by 32. This is an ASCII-specific technique.
    for (size_t i = 0; lowercase[i] != '\0'; i++) {
        if (lowercase[i] >= 'a' && lowercase[i] <= 'z') {
            lowercase[i] = (char)(lowercase[i] - ('a' - 'A'));
        }
    }

    printf("Uppercase: %s\n", lowercase);

    // --------------------------------------------------
    // 4. Converting uppercase to lowercase manually
    // --------------------------------------------------

    char uppercase[] = "HELLO C";

    // Convert uppercase ASCII letters to lowercase.
    for (size_t i = 0; uppercase[i] != '\0'; i++) {
        if (uppercase[i] >= 'A' && uppercase[i] <= 'Z') {
            uppercase[i] = (char)(uppercase[i] + ('a' - 'A'));
        }
    }

    printf("Lowercase: %s\n", uppercase);

    // --------------------------------------------------
    // 5. Removing a character by shifting
    // --------------------------------------------------

    char removeCharacter[] = "Hello World";

    // Find the first space.
    size_t position = 0;

    while (removeCharacter[position] != '\0' &&
           removeCharacter[position] != ' ') {
        position++;
    }

    if (removeCharacter[position] == ' ') {
        // Shift everything after the space one position left.
        // Copy the null terminator too, so the string remains valid.
        size_t j = position;

        while (removeCharacter[j] != '\0') {
            removeCharacter[j] = removeCharacter[j + 1];
            j++;
        }
    }

    printf("Removed space: %s\n", removeCharacter);

    // --------------------------------------------------
    // 6. Shortening a string using the null terminator
    // --------------------------------------------------

    char shorten[] = "Programming";

    // Placing '\0' at index 4 makes the visible string "Prog".
    // The remaining characters still exist in the array,
    // but they are no longer part of the C string.
    shorten[4] = '\0';

    printf("Shortened string: %s\n", shorten);
    printf("Shortened length: %zu\n", strlen(shorten));

    // --------------------------------------------------
    // 7. Clearing a string
    // --------------------------------------------------

    char clearString[] = "Some text";

    // Setting the first character to '\0' makes it empty.
    clearString[0] = '\0';

    printf("Cleared string: \"%s\"\n", clearString);
    printf("Cleared length: %zu\n", strlen(clearString));

    // --------------------------------------------------
    // 8. Modifying a string through a pointer
    // --------------------------------------------------

    char pointerString[] = "Pointer";
    char *ptr = pointerString;

    // The pointer refers to the original array.
    // Changes through the pointer modify that array.
    *(ptr + 0) = 'J';
    ptr[1] = 'a';

    printf("Pointer modification: %s\n", pointerString);

    // --------------------------------------------------
    // 9. Modifying a string literal (unsafe)
    // --------------------------------------------------

    // A string literal is not modifiable.
    const char *literal = "Hello";

    // This compiles because literal is a pointer,
    // but the pointed-to data must not be modified.
    //
    // literal[0] = 'J';
    //
    // Expected outcome:
    // - May compile if uncommented.
    // - Runtime behavior is undefined.
    // - May cause a segmentation fault or crash.
    // - May appear to work on some systems.

    // --------------------------------------------------
    // 10. Inserting a character with available capacity
    // --------------------------------------------------

    char insertCharacter[20] = "Hello";

    // Insert '!' at the end by replacing '\0'.
    size_t length = strlen(insertCharacter);

    insertCharacter[length] = '!';
    insertCharacter[length + 1] = '\0';

    printf("Inserted character: %s\n", insertCharacter);

    return 0;
}

#include <stdio.h>

int main(void) {
    // A C string is a sequence of characters ending with '\0'.
    char greeting[] = "Hello";

    // The compiler automatically adds the null terminator.
    // Actual memory layout:
    // ['H']['e']['l']['l']['o']['\0']

    printf("String: %s\n", greeting);

    // sizeof includes the null terminator because this is an array.
    size_t arraySize = sizeof greeting;

    printf("Array size: %zu bytes\n", arraySize);

    // strlen is not introduced yet; manually count characters
    // before the null terminator.
    size_t characterCount = 0;

    while (greeting[characterCount] != '\0') {
        characterCount++;
    }

    printf("Character count: %zu\n", characterCount);

    // Access individual characters.
    char firstCharacter = greeting[0];
    char lastCharacter = greeting[4];

    printf("First character: %c\n", firstCharacter);
    printf("Last character: %c\n", lastCharacter);

    // The null terminator marks the end of the string.
    char terminator = greeting[5];

    printf("Terminator value: %d\n", (int)terminator);

    // A character array without a null terminator is not
    // automatically a valid C string.
    char characters[] = {'C', ' ', 'L', 'a', 'n', 'g'};

    size_t rawArraySize = sizeof characters;

    printf("\nCharacter array size: %zu bytes\n", rawArraySize);

    // This array contains characters but is not a C string.
    // Using %s on it causes undefined behavior because there
    // is no guaranteed null terminator.
    //
    // printf("%s\n", characters);

    // Correctly terminated character array.
    char validString[] = {'C', ' ', 'L', 'a', 'n', 'g', '\0'};

    printf("Valid string: %s\n", validString);

    return 0;
}

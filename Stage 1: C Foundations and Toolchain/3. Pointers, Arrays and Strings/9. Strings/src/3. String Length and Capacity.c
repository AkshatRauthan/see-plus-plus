#include <stdio.h>
#include <string.h>

int main(void) {
    // Array initialized from a string literal.
    // The compiler includes the null terminator.
    char greeting[] = "Hello";

    // strlen counts characters up to, but not including, '\0'.
    size_t stringLength = strlen(greeting);

    // sizeof measures the entire array in bytes,
    // including the null terminator.
    size_t arrayCapacity = sizeof greeting;

    printf("String: %s\n", greeting);
    printf("String length: %zu\n", stringLength);
    printf("Array capacity: %zu bytes\n", arrayCapacity);

    // A larger array with unused capacity.
    char message[20] = "Hello";

    size_t messageLength = strlen(message);
    size_t messageCapacity = sizeof message;

    printf("\nMessage: %s\n", message);
    printf("Message length: %zu\n", messageLength);
    printf("Message capacity: %zu bytes\n", messageCapacity);
    printf("Unused capacity: %zu bytes\n",
           messageCapacity - messageLength - 1);

    // Empty string: length is zero, but storage is one byte.
    char empty[] = "";

    size_t emptyLength = strlen(empty);
    size_t emptyCapacity = sizeof empty;

    printf("\nEmpty string length: %zu\n", emptyLength);
    printf("Empty string capacity: %zu bytes\n", emptyCapacity);

    // sizeof on a pointer does not measure the string.
    const char *ptr = "Programming";

    size_t pointerSize = sizeof ptr;
    size_t pointedStringLength = strlen(ptr);

    printf("\nPointer string: %s\n", ptr);
    printf("Pointer size: %zu bytes\n", pointerSize);
    printf("Pointed string length: %zu\n", pointedStringLength);

    // strlen requires a valid null-terminated string.
    char characters[3] = {'A', 'B', 'C'};

    // Expected: Compiles; Clang may warn depending on analysis.
    // Runtime: Undefined behavior because no terminator exists
    // within this array. May read beyond it or crash.
    //
    // size_t invalidLength = strlen(characters);

    // Correct: Provide a null terminator.
    char validCharacters[4] = {'A', 'B', 'C', '\0'};

    size_t validLength = strlen(validCharacters);

    printf("\nValid character array length: %zu\n", validLength);

    return 0;
}

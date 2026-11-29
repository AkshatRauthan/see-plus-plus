#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Correctly Sized String Buffer
    // --------------------------------------------------

    // "Hello" requires 6 bytes, including '\0'.
    char message[6] = "Hello";

    printf("Valid string: %s\n", message);
    printf("String length: %zu\n", strlen(message));
    printf("Buffer capacity: %zu bytes\n", sizeof message);

    // --------------------------------------------------
    // 2. Missing Null Terminator
    // --------------------------------------------------

    char invalidString[5] = {'H', 'e', 'l', 'l', 'o'};

    // This array does not contain a terminating '\0'.
    //
    // Expected: Compiles successfully.
    // Runtime: printf("%s") may read beyond the array,
    // print extra garbage characters, or crash.
    // ASan should detect a stack-buffer-overflow in typical cases.
    //
    // printf("Invalid string: %s\n", invalidString);

    // --------------------------------------------------
    // 3. String Buffer Overflow
    // --------------------------------------------------

    char smallBuffer[5];

    // "Hello" requires 6 bytes, but smallBuffer has only 5.
    //
    // Expected: Compiler may warn about the overflow.
    // Runtime: Writes beyond the buffer; may corrupt memory or crash.
    // ASan should detect a stack-buffer-overflow.
    //
    // strcpy(smallBuffer, "Hello");

    // --------------------------------------------------
    // 4. Safe String Copy Using snprintf
    // --------------------------------------------------

    char safeBuffer[10];

    int written = snprintf(safeBuffer, sizeof safeBuffer, "%s", "Hello");

    if (written < 0 || (size_t)written >= sizeof safeBuffer) {
        printf("String did not fit in the destination buffer.\n");
        return 1;
    }

    printf("Safely copied string: %s\n", safeBuffer);

    // --------------------------------------------------
    // 5. Bounded Input Using fgets
    // --------------------------------------------------

    char inputBuffer[20];

    printf("Enter a word: ");

    // fgets reads at most sizeof(inputBuffer) - 1 characters
    // and adds a terminating null character when successful.
    if (fgets(inputBuffer, sizeof inputBuffer, stdin) == NULL) {
        printf("Input failed.\n");
        return 1;
    }

    // Remove the newline if it was captured.
    inputBuffer[strcspn(inputBuffer, "\n")] = '\0';

    printf("You entered: %s\n", inputBuffer);

    // --------------------------------------------------
    // 6. Safe Character-by-Character Initialization
    // --------------------------------------------------

    char initializedBuffer[6];

    // Initialize all elements, including the terminator.
    initializedBuffer[0] = 'W';
    initializedBuffer[1] = 'o';
    initializedBuffer[2] = 'r';
    initializedBuffer[3] = 'l';
    initializedBuffer[4] = 'd';
    initializedBuffer[5] = '\0';

    printf("Manually initialized string: %s\n", initializedBuffer);

    return 0;
}

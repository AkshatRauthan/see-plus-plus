#include <stdio.h>
#include <string.h>

// Manually demonstrates the basic idea behind strtok().
// This implementation uses static state, like strtok().
// It is not a complete replacement for the standard function.
char *MyStrtok(char *string, const char *delimiters) {
    static char *next_position = NULL;

    // A non-NULL argument starts a new tokenization sequence.
    if (string != NULL) {
        next_position = string;
    }

    if (next_position == NULL) {
        return NULL;
    }

    // Skip leading delimiters.
    next_position += strspn(next_position, delimiters);

    // No more tokens remain.
    if (*next_position == '\0') {
        next_position = NULL;
        return NULL;
    }

    // The current position is the beginning of the token.
    char *token = next_position;

    // Find the next delimiter.
    next_position += strcspn(next_position, delimiters);

    if (*next_position != '\0') {
        // Replace delimiter with a null terminator.
        *next_position = '\0';
        next_position++;
    } else {
        // End of input string.
        next_position = NULL;
    }

    return token;
}

int main(void) {
    // strtok() modifies the original character array.
    char text[] = "C,Programming,Language";

    // 1. Basic tokenization.
    printf("1. Basic tokenization:\n");

    char *token = strtok(text, ",");

    while (token != NULL) {
        printf("   %s\n", token);
        token = strtok(NULL, ",");
    }

    // 2. Multiple delimiter characters.
    char data[] = "C;C++;Python,Go Java";

    printf("\n2. Multiple delimiters:\n");

    token = strtok(data, ";, ");

    while (token != NULL) {
        printf("   %s\n", token);
        token = strtok(NULL, ";, ");
    }

    // 3. Consecutive delimiters are treated as one separator.
    char repeated[] = "one,,,two;;three";

    printf("\n3. Consecutive delimiters:\n");

    token = strtok(repeated, ",;");

    while (token != NULL) {
        printf("   %s\n", token);
        token = strtok(NULL, ",;");
    }

    // 4. Leading and trailing delimiters are skipped.
    char padded[] = ",,Hello,World,,";

    printf("\n4. Leading and trailing delimiters:\n");

    token = strtok(padded, ",");

    while (token != NULL) {
        printf("   %s\n", token);
        token = strtok(NULL, ",");
    }

    // 5. Tokenize a string with a single token.
    char single[] = "Programming";

    printf("\n5. Single token:\n");

    token = strtok(single, ",");

    if (token != NULL) {
        printf("   %s\n", token);
    }

    // 6. Tokenize an empty string.
    char empty[] = "";

    printf("\n6. Empty string:\n");

    token = strtok(empty, ",");

    if (token == NULL) {
        printf("   No tokens found\n");
    }

    // 7. Tokenize a simple CSV-like record.
    char record[] = "101,Alan,Developer";

    printf("\n7. Record fields:\n");

    token = strtok(record, ",");

    while (token != NULL) {
        printf("   Field: %s\n", token);
        token = strtok(NULL, ",");
    }

    // 8. Demonstrate that strtok() modifies the original array.
    char modified[] = "red,green,blue";

    printf("\n8. Original array after tokenization:\n");

    token = strtok(modified, ",");

    while (token != NULL) {
        printf("   Token: %s\n", token);
        token = strtok(NULL, ",");
    }

    printf("   Modified array: %s\n", modified);

    // 9. Use the manual implementation.
    char manual[] = "Linux:Clang:LLDB";

    printf("\n9. Manual tokenization:\n");

    token = MyStrtok(manual, ":");

    while (token != NULL) {
        printf("   %s\n", token);
        token = MyStrtok(NULL, ":");
    }

    // 10. Restart tokenization with a new string.
    char first_input[] = "one-two";
    char second_input[] = "three-four";

    printf("\n10. Restart tokenization:\n");

    token = strtok(first_input, "-");

    while (token != NULL) {
        printf("   %s\n", token);
        token = strtok(NULL, "-");
    }

    // Passing a new non-NULL string starts a new sequence.
    token = strtok(second_input, "-");

    while (token != NULL) {
        printf("   %s\n", token);
        token = strtok(NULL, "-");
    }

    /*
    // DANGEROUS EXAMPLE — do not execute:

    const char *text = "Hello,World";

    char *token = strtok(text, ",");

    // strtok() modifies its input by replacing delimiters
    // with null terminators.
    //
    // Here, text points to a string literal, which must
    // not be modified.
    //
    // RESULT:
    // Undefined behavior. It may crash, trigger a memory
    // protection fault, or appear to work.
    //
    // Use a writable character array instead:
    //
    // char text[] = "Hello,World";
    */

    return 0;
}

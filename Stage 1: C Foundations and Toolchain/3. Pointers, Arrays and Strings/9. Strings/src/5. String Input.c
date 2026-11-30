#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Reading a single word using scanf
    // --------------------------------------------------

    char name[50];

    printf("Enter your name (single word): ");

    // %49s limits input to 49 characters, leaving one byte
    // for the null terminator in the 50-byte buffer.
    if (scanf("%49s", name) != 1) {
        printf("Failed to read name.\n");
        return 1;
    }

    printf("Name: %s\n", name);

    // scanf with %s stops reading at whitespace.
    // Any remaining characters on the input line stay in stdin.

    // --------------------------------------------------
    // 2. Reading a full line using fgets
    // --------------------------------------------------

    // Consume the remaining characters from the previous line.
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        // Discard remaining input.
    }

    char address[100];

    printf("\nEnter your address: ");

    // fgets reads at most sizeof(address) - 1 characters
    // and appends '\0' when successful.
    if (fgets(address, sizeof address, stdin) == NULL) {
        printf("Failed to read address.\n");
        return 1;
    }

    // fgets may retain the newline if it fits in the buffer.
    // Remove it if present.
    address[strcspn(address, "\n")] = '\0';

    printf("Address: %s\n", address);

    // --------------------------------------------------
    // 3. Reading a bounded string with scanf
    // --------------------------------------------------

    char city[20];

    printf("\nEnter your city (single word): ");

    // Width prevents writing beyond the destination capacity.
    if (scanf("%19s", city) != 1) {
        printf("Failed to read city.\n");
        return 1;
    }

    printf("City: %s\n", city);

    // --------------------------------------------------
    // 4. Demonstrating whitespace behavior
    // --------------------------------------------------

    char firstWord[20];
    char secondWord[20];

    printf("\nEnter two words: ");

    if (scanf("%19s %19s", firstWord, secondWord) != 2) {
        printf("Failed to read both words.\n");
        return 1;
    }

    printf("First word: %s\n", firstWord);
    printf("Second word: %s\n", secondWord);

    // --------------------------------------------------
    // 5. Reading a line with a fixed buffer
    // --------------------------------------------------

    // Clear remaining characters on the input line.
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // Discard remaining input.
    }

    char sentence[30];

    printf("\nEnter a sentence: ");

    if (fgets(sentence, sizeof sentence, stdin) == NULL) {
        printf("Failed to read sentence.\n");
        return 1;
    }

    sentence[strcspn(sentence, "\n")] = '\0';

    printf("Sentence: %s\n", sentence);

    return 0;
}

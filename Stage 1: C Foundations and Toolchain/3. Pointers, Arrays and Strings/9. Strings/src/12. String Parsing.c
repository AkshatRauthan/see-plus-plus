#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Extracting a substring manually
    // --------------------------------------------------

    char text[] = "Hello World";

    // Point to the beginning of "World".
    char *substring = text + 6;

    // This doesn't create a new string.
    // It points into the original array.
    printf("Extracted substring: %s\n", substring);

    // --------------------------------------------------
    // 2. Extracting a fixed-length substring
    // --------------------------------------------------

    char source[] = "Programming";
    char extracted[5];

    // Copy the first 4 characters manually.
    for (size_t i = 0; i < 4; i++) {
        extracted[i] = source[i];
    }

    // Add the null terminator to form a valid string.
    extracted[4] = '\0';

    printf("Fixed substring: %s\n", extracted);

    // --------------------------------------------------
    // 3. Parsing using strchr()
    // --------------------------------------------------

    char email[] = "user@example.com";

    // Find the '@' separator.
    char *separator = strchr(email, '@');

    if (separator != NULL) {
        // Calculate the length of the part before '@'.
        size_t usernameLength = (size_t)(separator - email);

        char username[50];

        // Copy the username into a separate array.
        memcpy(username, email, usernameLength);

        // Terminate the extracted username.
        username[usernameLength] = '\0';

        printf("Username: %s\n", username);
        printf("Domain: %s\n", separator + 1);
    }

    // --------------------------------------------------
    // 4. Parsing colon-separated values manually
    // --------------------------------------------------

    char data[] = "John:25:Developer";

    char *firstSeparator = strchr(data, ':');

    if (firstSeparator != NULL) {
        // The first field starts at the beginning.
        size_t nameLength = (size_t)(firstSeparator - data);
        char name[50];

        memcpy(name, data, nameLength);
        name[nameLength] = '\0';

        // Find the second separator after the first.
        char *secondSeparator = strchr(firstSeparator + 1, ':');

        if (secondSeparator != NULL) {
            size_t ageLength =
                (size_t)(secondSeparator - (firstSeparator + 1));

            char age[10];

            memcpy(age, firstSeparator + 1, ageLength);
            age[ageLength] = '\0';

            // The final field extends to the string terminator.
            char *occupation = secondSeparator + 1;

            printf("Name: %s\n", name);
            printf("Age: %s\n", age);
            printf("Occupation: %s\n", occupation);
        }
    }

    // --------------------------------------------------
    // 5. Tokenizing using strtok()
    // --------------------------------------------------

    // strtok modifies the input string, so use a mutable array.
    char csv[] = "apple,banana,orange,grape";

    // The first call passes the original string.
    char *token = strtok(csv, ",");

    while (token != NULL) {
        printf("Token: %s\n", token);

        // Subsequent calls pass NULL to continue
        // tokenizing the same original string.
        token = strtok(NULL, ",");
    }

    // --------------------------------------------------
    // 6. Tokenizing a string with multiple delimiters
    // --------------------------------------------------

    char sentence[] = "C;Programming,is fun";

    // Any character in the delimiter string is treated
    // as a separator: ';', ',' or ' '.
    token = strtok(sentence, ";, ");

    while (token != NULL) {
        printf("Word: %s\n", token);
        token = strtok(NULL, ";, ");
    }

    // --------------------------------------------------
    // 7. Demonstrating strtok() modifying the string
    // --------------------------------------------------

    char original[] = "one,two,three";

    printf("Before parsing: %s\n", original);

    token = strtok(original, ",");

    if (token != NULL) {
        printf("First token: %s\n", token);
    }

    // strtok replaces delimiters with '\0'.
    // The original array is no longer the same string.
    printf("After parsing: %s\n", original);

    // --------------------------------------------------
    // 8. Handling consecutive delimiters
    // --------------------------------------------------

    char values[] = "red,,green,,,blue";

    // strtok skips consecutive delimiters.
    // It does not return empty tokens for them.
    token = strtok(values, ",");

    while (token != NULL) {
        printf("Value: %s\n", token);
        token = strtok(NULL, ",");
    }

    return 0;
}

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>

// --------------------------------------------------
// 1. Safe string copying
// --------------------------------------------------
// Copies a null-terminated string into a destination
// buffer using snprintf().
//
// Returns true when the complete string was copied.
// Returns false if the input is invalid, the destination
// is too small, or truncation occurs.
bool CopyText(char *destination,
              size_t capacity,
              const char *source) {
    if (destination == NULL || source == NULL || capacity == 0) {
        return false;
    }

    int result = snprintf(destination, capacity, "%s", source);

    if (result < 0 || (size_t)result >= capacity) {
        return false;
    }

    return true;
}

// --------------------------------------------------
// 2. Compare structures by their member values
// --------------------------------------------------
// Do not use memcmp() for general structure equality,
// because padding bytes may differ.
typedef struct {
    int id;
    char name[32];
    double score;
} Student;

bool StudentsEqual(const Student *first,
                  const Student *second) {
    if (first == NULL || second == NULL) {
        return false;
    }

    return first->id == second->id &&
           strcmp(first->name, second->name) == 0 &&
           first->score == second->score;
}

// --------------------------------------------------
// 3. Print a memory region as hexadecimal bytes
// --------------------------------------------------
void PrintBytes(const void *memory, size_t count) {
    const unsigned char *bytes = memory;

    for (size_t i = 0; i < count; i++) {
        printf("%02X ", (unsigned int)bytes[i]);
    }

    printf("\n");
}

int main(void) {
    // 1. Calculate string length separately from capacity.
    char message[32] = "Hello, C!";

    printf("1. String length: %zu\n", strlen(message));
    printf("   Buffer capacity: %zu\n", sizeof message);
    printf("   Required capacity: %zu\n", strlen(message) + 1);

    // 2. Copy a string into a sufficiently large buffer.
    char destination[32];

    if (CopyText(destination, sizeof destination, message)) {
        printf("2. Safe string copy: %s\n", destination);
    }

    // 3. Detect insufficient destination capacity.
    char small_buffer[5];

    bool copied = CopyText(
        small_buffer,
        sizeof small_buffer,
        "Hello, World!"
    );

    printf("3. Small buffer copy: %s\n",
           copied ? "Complete" : "Failed or truncated");

    // CopyText() uses snprintf(), which still null-terminates
    // the destination when capacity is greater than zero.
    printf("   Truncated contents: %s\n", small_buffer);

    // 4. Concatenate strings after checking available capacity.
    char greeting[32] = "Hello";

    const char *name = " World";

    size_t used = strlen(greeting);
    size_t available = sizeof greeting - used - 1;

    if (strlen(name) <= available) {
        strcat(greeting, name);
    }

    printf("4. Safe concatenation: %s\n", greeting);

    // 5. Compare strings by their contents.
    char first_text[] = "Systems";
    char second_text[] = "Systems";

    printf("5. String comparison: %s\n",
           strcmp(first_text, second_text) == 0
               ? "Equal"
               : "Different");

    // 6. Search for a character.
    char path[] = "documents/report.txt";

    char *separator = strrchr(path, '/');

    if (separator != NULL) {
        printf("6. Filename: %s\n", separator + 1);
    }

    // 7. Search for a substring.
    char sentence[] = "C provides powerful memory functions.";

    char *found = strstr(sentence, "memory");

    printf("7. Substring search: %s\n",
           found != NULL ? "Found" : "Not found");

    // 8. Tokenize a mutable string.
    char input[] = "red,green,blue";

    printf("8. Tokenized values:");

    char *token = strtok(input, ",");

    while (token != NULL) {
        printf(" %s", token);
        token = strtok(NULL, ",");
    }

    printf("\n");

    // 9. Copy raw binary data.
    unsigned char source[] = {
        0x10, 0x20, 0x30, 0x40
    };

    unsigned char copied_data[sizeof source];

    memcpy(copied_data, source, sizeof source);

    printf("9. Copied binary data: ");
    PrintBytes(copied_data, sizeof copied_data);

    // 10. Safely move overlapping memory.
    char text[] = "ABCDEFG";

    memmove(text + 2, text, 5);

    printf("10. Overlapping memory move: %s\n", text);

    // 11. Initialize an integer array semantically.
    int numbers[5] = {0};

    printf("11. Initialized integers:");

    for (size_t i = 0; i < sizeof numbers / sizeof numbers[0]; i++) {
        printf(" %d", numbers[i]);
    }

    printf("\n");

    // 12. Demonstrate why memset(..., 1, ...) is not
    // equivalent to assigning integer value 1.
    int values[2] = {0};

    memset(values, 1, sizeof values);

    printf("12. Integers after byte fill: %d %d\n",
           values[0], values[1]);

    // On common systems with 8-bit bytes and 32-bit int,
    // each integer commonly becomes 0x01010101.
    // This is a byte pattern, not integer value 1.

    // 13. Search a binary buffer, including null bytes.
    unsigned char packet[] = {
        0x45, 0x00, 0x12, 0x34, 0xFF
    };

    unsigned char *marker = memchr(
        packet,
        0xFF,
        sizeof packet
    );

    if (marker != NULL) {
        printf("13. Marker position: %td\n",
               marker - packet);
    }

    // 14. Compare binary buffers.
    unsigned char packet_copy[] = {
        0x45, 0x00, 0x12, 0x34, 0xFF
    };

    printf("14. Binary comparison: %s\n",
           memcmp(packet, packet_copy, sizeof packet) == 0
               ? "Equal"
               : "Different");

    // 15. Compare structures by member values.
    Student student_a = {
        .id = 101,
        .name = "Alice",
        .score = 95.5
    };

    Student student_b = {
        .id = 101,
        .name = "Alice",
        .score = 95.5
    };

    printf("15. Structure comparison: %s\n",
           StudentsEqual(&student_a, &student_b)
               ? "Equal"
               : "Different");

    // 16. Copy a structure using structure assignment.
    Student student_copy = student_a;

    printf("16. Structure copy: %s\n",
           StudentsEqual(&student_a, &student_copy)
               ? "Successful"
               : "Failed");

    return 0;
}

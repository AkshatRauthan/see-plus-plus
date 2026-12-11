#include <stdio.h>
#include <stddef.h>

/*
 * Generic callback types.
 *
 * The callback receives a pointer to an element and a context pointer.
 * The actual element type is determined by the caller.
 */
typedef void (*ProcessCallback)(void *element, void *context);
typedef int (*CompareCallback)(
    const void *first,
    const void *second,
    void *context
);

/*
 * Generic function that processes an array.
 *
 * It does not need to know the element type or element size.
 * It simply forwards each element to the callback.
 */
void ProcessArray(
    void *array,
    size_t element_size,
    size_t count,
    ProcessCallback callback,
    void *context
) {
    if (array == NULL || callback == NULL || element_size == 0) {
        return;
    }

    unsigned char *bytes = array;

    for (size_t i = 0; i < count; i++) {
        void *element = bytes + (i * element_size);

        callback(element, context);
    }
}

/*
 * Generic search function.
 *
 * Returns the index of the first matching element.
 * Returns -1 when no match is found.
 *
 * This educational example uses int for the index result.
 * Extremely large arrays may exceed the representable range.
 */
int FindElement(
    const void *array,
    size_t element_size,
    size_t count,
    const void *target,
    CompareCallback compare,
    void *context
) {
    if (array == NULL || target == NULL ||
        compare == NULL || element_size == 0) {
        return -1;
    }

    const unsigned char *bytes = array;

    for (size_t i = 0; i < count; i++) {
        const void *element = bytes + (i * element_size);

        if (compare(element, target, context) == 0) {
            return (int)i;
        }
    }

    return -1;
}

/*
 * Callback context for integer processing.
 */
typedef struct {
    int multiplier;
    int total;
} IntegerContext;

/*
 * Processes an integer element.
 */
void ProcessInteger(void *element, void *context) {
    int *value = element;
    IntegerContext *state = context;

    if (value == NULL || state == NULL) {
        return;
    }

    *value *= state->multiplier;
    state->total += *value;
}

/*
 * Callback context for string processing.
 */
typedef struct {
    size_t total_length;
} StringContext;

/*
 * Counts the characters in a string.
 */
void ProcessString(void *element, void *context) {
    const char **string = element;
    StringContext *state = context;

    if (string == NULL || *string == NULL || state == NULL) {
        return;
    }

    const char *current = *string;
    size_t length = 0;

    while (current[length] != '\0') {
        length++;
    }

    state->total_length += length;

    printf("String: %s, length: %zu\n", *string, length);
}

/*
 * Integer comparison callback.
 *
 * The first argument is an array element.
 * The second argument is the search target.
 */
int CompareIntegers(
    const void *first,
    const void *second,
    void *context
) {
    (void)context;

    const int *a = first;
    const int *b = second;

    if (*a < *b) {
        return -1;
    }

    if (*a > *b) {
        return 1;
    }

    return 0;
}

/*
 * String pointer comparison callback.
 */
int CompareStrings(
    const void *first,
    const void *second,
    void *context
) {
    (void)context;

    const char *const *a = first;
    const char *const *b = second;

    const char *left = *a;
    const char *right = *b;

    while (*left != '\0' && *left == *right) {
        left++;
        right++;
    }

    return (unsigned char)*left - (unsigned char)*right;
}

int main(void) {
    /*
     * Example 1: Process an integer array.
     */
    int numbers[] = {2, 4, 6, 8, 10};
    size_t number_count = sizeof(numbers) / sizeof(numbers[0]);

    IntegerContext integer_context = {
        .multiplier = 3,
        .total = 0
    };

    printf("=== Generic integer processing ===\n");

    ProcessArray(
        numbers,
        sizeof(numbers[0]),
        number_count,
        ProcessInteger,
        &integer_context
    );

    printf("Modified integers: ");

    for (size_t i = 0; i < number_count; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\nTotal: %d\n", integer_context.total);

    /*
     * Example 2: Process an array of string pointers.
     */
    const char *words[] = {
        "Clang",
        "Linux",
        "Systems",
        "Programming"
    };

    size_t word_count = sizeof(words) / sizeof(words[0]);

    StringContext string_context = {
        .total_length = 0
    };

    printf("\n=== Generic string processing ===\n");

    ProcessArray(
        words,
        sizeof(words[0]),
        word_count,
        ProcessString,
        &string_context
    );

    printf("Total string length: %zu\n", string_context.total_length);

    /*
     * Example 3: Search an integer array.
     */
    int search_numbers[] = {10, 20, 30, 40, 50};
    int integer_target = 30;

    int integer_index = FindElement(
        search_numbers,
        sizeof(search_numbers[0]),
        sizeof(search_numbers) / sizeof(search_numbers[0]),
        &integer_target,
        CompareIntegers,
        NULL
    );

    printf("\n=== Generic integer search ===\n");

    if (integer_index >= 0) {
        printf("Found %d at index %d\n", integer_target, integer_index);
    } else {
        printf("Integer not found\n");
    }

    /*
     * Example 4: Search an array of string pointers.
     */
    const char *search_words[] = {
        "Apple",
        "Banana",
        "Cherry",
        "Mango"
    };

    const char *string_target = "Cherry";

    int string_index = FindElement(
        search_words,
        sizeof(search_words[0]),
        sizeof(search_words) / sizeof(search_words[0]),
        &string_target,
        CompareStrings,
        NULL
    );

    printf("\n=== Generic string search ===\n");

    if (string_index >= 0) {
        printf("Found %s at index %d\n", string_target, string_index);
    } else {
        printf("String not found\n");
    }

    return 0;
}

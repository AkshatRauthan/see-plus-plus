
#include <stdio.h>
#include <stddef.h>

// --------------------------------------------------
// Functions used throughout this exercise.
// --------------------------------------------------

// Accepts two integers and returns an integer.
int Add(int first, int second) {
    return first + second;
}

// Accepts two doubles and returns a double.
double CalculateAverage(double first, double second) {
    return (first + second) / 2.0;
}

// Accepts an integer and returns a pointer to an integer.
int *GetIntegerPointer(int *value) {
    return value;
}

// Accepts a string and returns its length.
size_t GetStringLength(const char *string) {
    size_t length = 0;

    while (string[length] != '\0') {
        length++;
    }

    return length;
}

// Accepts an integer and prints it.
void PrintInteger(int value) {
    printf("Printed value: %d\n", value);
}

// Accepts two integers and returns whether they are equal.
int AreEqual(int first, int second) {
    return first == second;
}

int main(void) {
    // 1. Basic function pointer declaration.
    int (*operation)(int, int) = Add;

    printf("1. Basic pointer: %d\n",
           operation(10, 20));

    // 2. Function pointer with double parameters.
    double (*average)(double, double) = CalculateAverage;

    printf("2. Double pointer: %.2f\n",
           average(10.0, 20.0));

    // 3. Function pointer returning void.
    void (*printer)(int) = PrintInteger;

    printer(100);

    // 4. Function pointer returning a pointer.
    int number = 500;

    int *(*pointer_function)(int *) = GetIntegerPointer;

    int *result = pointer_function(&number);

    printf("4. Pointer return: %d\n", *result);

    // 5. Function pointer using size_t.
    size_t (*length_function)(const char *) = GetStringLength;

    printf("5. String length: %zu\n",
           length_function("Function Pointers"));

    // 6. Create a typedef for a function pointer.
    //
    // Operation is now an alias for:
    // int (*)(int, int)
    typedef int (*Operation)(int, int);

    Operation add_operation = Add;

    printf("6. Typedef pointer: %d\n",
           add_operation(5, 7));

    // 7. Reassign the typedef-based pointer.
    add_operation = AreEqual;

    printf("7. Reassigned pointer: %d\n",
           add_operation(5, 5));

    // 8. Declare a function pointer using a typedef.
    typedef double (*AverageFunction)(double, double);

    AverageFunction average_operation = CalculateAverage;

    printf("8. Average typedef: %.2f\n",
           average_operation(12.0, 18.0));

    // 9. Declare a pointer to a function returning a pointer.
    //
    // GetIntegerPointer:
    // int *GetIntegerPointer(int *);
    //
    // Pointer to that function:
    // int *(*pointer)(int *);
    int *(*get_pointer)(int *) = GetIntegerPointer;

    result = get_pointer(&number);

    printf("9. Function returning pointer: %d\n", *result);

    // 10. Function pointer typedef with a pointer return.
    typedef int *(*IntegerPointerFunction)(int *);

    IntegerPointerFunction get_integer = GetIntegerPointer;

    result = get_integer(&number);

    printf("10. Pointer typedef result: %d\n", *result);

    // 11. Declare a pointer to a function accepting
    // a pointer to a constant character.
    typedef size_t (*StringLengthFunction)(const char *);

    StringLengthFunction string_length = GetStringLength;

    printf("11. String length typedef: %zu\n",
           string_length("Hello"));

    // 12. A function pointer with three parameters.
    int (*three_arguments)(int, int) = Add;

    printf("12. Three-related declaration: %d\n",
           three_arguments(30, 40));

    // 13. Function pointer initialized to NULL.
    Operation optional_operation = NULL;

    if (optional_operation != NULL) {
        printf("13. Optional result: %d\n",
               optional_operation(1, 2));
    } else {
        printf("13. Optional pointer is NULL\n");
    }

    // 14. Function pointer with const pointer parameters.
    //
    // The function cannot modify the integer through
    // either parameter.
    int (*comparison)(int, int) = AreEqual;

    printf("14. Comparison: %s\n",
           comparison(10, 10) ? "Equal" : "Different");

    return 0;
}

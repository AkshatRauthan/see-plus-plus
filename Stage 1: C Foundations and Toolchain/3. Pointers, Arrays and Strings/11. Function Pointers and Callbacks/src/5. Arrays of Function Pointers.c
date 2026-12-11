#include <stdio.h>
#include <stddef.h>

// All arithmetic functions share this signature.
typedef int (*BinaryOperation)(int, int);

// --------------------------------------------------
// Arithmetic operations.
// --------------------------------------------------

int Add(int first, int second) {
    return first + second;
}

int Subtract(int first, int second) {
    return first - second;
}

int Multiply(int first, int second) {
    return first * second;
}

int Divide(int first, int second) {
    if (second == 0) {
        printf("Error: Division by zero.\n");
        return 0;
    }

    return first / second;
}

int Modulo(int first, int second) {
    if (second == 0) {
        printf("Error: Modulo by zero.\n");
        return 0;
    }

    return first % second;
}

// --------------------------------------------------
// Other functions with compatible signatures.
// --------------------------------------------------

int Maximum(int first, int second) {
    return first > second ? first : second;
}

int Minimum(int first, int second) {
    return first < second ? first : second;
}

int PowerOfTwo(int first, int second) {
    int result = 1;

    for (int index = 0; index < second; index++) {
        result *= first;
    }

    return result;
}

// --------------------------------------------------
// An array of function pointers.
// --------------------------------------------------

int main(void) {
    // Each array element stores a function address.
    BinaryOperation operations[] = {
        Add,
        Subtract,
        Multiply,
        Divide,
        Modulo,
        Maximum,
        Minimum,
        PowerOfTwo
    };

    const char *operation_names[] = {
        "Addition",
        "Subtraction",
        "Multiplication",
        "Division",
        "Modulo",
        "Maximum",
        "Minimum",
        "Power"
    };

    const size_t operation_count =
        sizeof(operations) / sizeof(operations[0]);

    const int first = 20;
    const int second = 5;

    // 1. Invoke every function through the array.
    printf("1. All operations:\n");

    for (size_t index = 0; index < operation_count; index++) {
        printf("   %s: %d\n",
               operation_names[index],
               operations[index](first, second));
    }

    // 2. Select an operation using an index.
    const size_t selected_index = 2;

    printf("2. Selected operation: %s\n",
           operation_names[selected_index]);

    printf("   Result: %d\n",
           operations[selected_index](10, 5));

    // 3. Reassign one array element.
    operations[0] = Multiply;

    printf("3. After reassignment: %d\n",
           operations[0](6, 7));

    // 4. Store an individual array element in a pointer.
    BinaryOperation selected_operation = operations[1];

    printf("4. Stored array element: %d\n",
           selected_operation(30, 10));

    // 5. Invoke a function using explicit dereferencing.
    printf("5. Explicit dereference: %d\n",
           (*operations[2])(8, 4));

    // 6. Check the array bounds before accessing an element.
    const size_t invalid_index = operation_count;

    if (invalid_index < operation_count) {
        printf("6. Result: %d\n",
               operations[invalid_index](1, 2));
    } else {
        printf("6. Index is out of bounds.\n");
    }

    // 7. Create an array with a NULL entry.
    BinaryOperation optional_operations[] = {
        Add,
        NULL,
        Multiply
    };

    printf("7. Optional operation:\n");

    for (size_t index = 0;
         index < sizeof(optional_operations) /
                 sizeof(optional_operations[0]);
         index++) {

        if (optional_operations[index] != NULL) {
            printf("   Index %zu: %d\n",
                   index,
                   optional_operations[index](4, 3));
        } else {
            printf("   Index %zu: NULL\n", index);
        }
    }

    // 8. Iterate over a subset of the operation table.
    printf("8. First three operations:\n");

    for (size_t index = 0; index < 3; index++) {
        printf("   %s = %d\n",
               operation_names[index],
               operations[index](2, 3));
    }

    return 0;
}

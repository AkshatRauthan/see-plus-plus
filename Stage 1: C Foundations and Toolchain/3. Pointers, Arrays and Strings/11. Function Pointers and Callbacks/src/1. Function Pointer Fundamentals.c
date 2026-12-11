#include <stdio.h>

// Ordinary functions.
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
        printf("Division by zero is not allowed.\n");
        return 0;
    }

    return first / second;
}

int main(void) {
    // 1. Declare a function pointer.
    //
    // This pointer can reference functions that:
    // - Return int.
    // - Accept two int parameters.
    int (*operation)(int, int);

    // 2. Assign the address of Add().
    //
    // The function name automatically converts to
    // a function pointer in this context.
    operation = Add;

    printf("1. Add through pointer: %d\n",
           operation(10, 5));

    // 3. Assign another function.
    operation = Subtract;

    printf("2. Subtract through pointer: %d\n",
           operation(10, 5));

    // 4. Assign Multiply().
    operation = Multiply;

    printf("3. Multiply through pointer: %d\n",
           operation(10, 5));

    // 5. Assign Divide().
    operation = Divide;

    printf("4. Divide through pointer: %d\n",
           operation(10, 5));

    // 6. Call using explicit dereferencing.
    //
    // These forms are equivalent:
    // operation(10, 5)
    // (*operation)(10, 5)
    operation = Add;

    printf("5. Explicit dereference: %d\n",
           (*operation)(20, 10));

    // 7. Assign using the address-of operator.
    operation = &Subtract;

    printf("6. Address-of assignment: %d\n",
           operation(20, 10));

    // 8. Compare function pointers.
    //
    // Both pointers refer to the same function.
    int (*first_pointer)(int, int) = Add;
    int (*second_pointer)(int, int) = Add;

    printf("7. Same function: %s\n",
           first_pointer == second_pointer
               ? "Yes"
               : "No");

    // 9. Compare pointers referencing different functions.
    second_pointer = Subtract;

    printf("8. Different functions: %s\n",
           first_pointer != second_pointer
               ? "Yes"
               : "No");

    // 10. Check a function pointer against NULL.
    int (*empty_pointer)(int, int) = NULL;

    printf("9. NULL pointer: %s\n",
           empty_pointer == NULL ? "Yes" : "No");

    // 11. Use a function pointer conditionally.
    if (empty_pointer != NULL) {
        printf("10. Result: %d\n",
               empty_pointer(1, 2));
    } else {
        printf("10. Function pointer is not assigned.\n");
    }

    return 0;
}

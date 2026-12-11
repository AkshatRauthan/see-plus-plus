#include <stdio.h>

// --------------------------------------------------
// Basic operations.
// All operations have the same function signature:
// int (int, int)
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

// --------------------------------------------------
// 1. Pass a function pointer directly as an argument.
// --------------------------------------------------

int Calculate(int first, int second, int (*operation)(int, int)) {
    if (operation == NULL) {
        printf("Error: Operation pointer is NULL.\n");
        return 0;
    }

    return operation(first, second);
}

// --------------------------------------------------
// 2. Use a typedef to simplify the declaration.
// --------------------------------------------------

typedef int (*BinaryOperation)(int, int);

int PerformOperation(int first, int second, BinaryOperation operation) {
    if (operation == NULL) {
        printf("Error: Operation pointer is NULL.\n");
        return 0;
    }

    return operation(first, second);
}

// --------------------------------------------------
// 3. Pass a function pointer to process an array.
// --------------------------------------------------

void ProcessArray(
    const int numbers[],
    size_t count,
    void (*processor)(int)
) {
    if (numbers == NULL || processor == NULL) {
        printf("Error: Invalid argument.\n");
        return;
    }

    for (size_t index = 0; index < count; index++) {
        processor(numbers[index]);
    }
}

void PrintSquare(int number) {
    printf("%d ", number * number);
}

void PrintDouble(int number) {
    printf("%d ", number * 2);
}

// --------------------------------------------------
// 4. Pass a comparison function to find a value.
// --------------------------------------------------

typedef int (*ComparisonFunction)(int, int);

int FindFirst(
    const int numbers[],
    size_t count,
    int target,
    ComparisonFunction comparison
) {
    if (numbers == NULL || comparison == NULL) {
        return -1;
    }

    for (size_t index = 0; index < count; index++) {
        if (comparison(numbers[index], target)) {
            return (int)index;
        }
    }

    return -1;
}

int IsEqual(int first, int second) {
    return first == second;
}

int IsGreater(int first, int second) {
    return first > second;
}

// --------------------------------------------------
// 5. Pass a function pointer to a generic executor.
// --------------------------------------------------

void ExecuteOperation(
    const char *name,
    int first,
    int second,
    BinaryOperation operation
) {
    if (name == NULL || operation == NULL) {
        printf("Error: Invalid operation.\n");
        return;
    }

    printf("%s(%d, %d) = %d\n",
           name,
           first,
           second,
           operation(first, second));
}

int main(void) {
    // 1. Pass Add directly.
    printf("1. Direct argument: %d\n",
           Calculate(10, 5, Add));

    // 2. Pass Subtract directly.
    printf("2. Subtraction: %d\n",
           Calculate(10, 5, Subtract));

    // 3. Pass Multiply directly.
    printf("3. Multiplication: %d\n",
           Calculate(10, 5, Multiply));

    // 4. Pass Divide directly.
    printf("4. Division: %d\n",
           Calculate(20, 5, Divide));

    // 5. Store a function pointer and pass the variable.
    BinaryOperation operation = Add;

    printf("5. Stored pointer: %d\n",
           Calculate(100, 50, operation));

    // 6. Reassign the pointer and pass it again.
    operation = Multiply;

    printf("6. Reassigned pointer: %d\n",
           Calculate(6, 7, operation));

    // 7. Pass a NULL function pointer.
    printf("7. NULL pointer: %d\n",
           Calculate(10, 5, NULL));

    // 8. Use the typedef-based receiving function.
    printf("8. Typedef argument: %d\n",
           PerformOperation(30, 10, Subtract));

    // 9. Process an array using PrintSquare.
    const int numbers[] = {1, 2, 3, 4, 5};
    const size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("9. Squares: ");
    ProcessArray(numbers, count, PrintSquare);
    printf("\n");

    // 10. Process the same array using PrintDouble.
    printf("10. Doubles: ");
    ProcessArray(numbers, count, PrintDouble);
    printf("\n");

    // 11. Find the first matching element.
    const int values[] = {10, 20, 30, 40, 50};
    const size_t value_count = sizeof(values) / sizeof(values[0]);

    int index = FindFirst(values, value_count, 30, IsEqual);

    printf("11. Equal value index: %d\n", index);

    // 12. Find the first element greater than a target.
    index = FindFirst(values, value_count, 25, IsGreater);

    printf("12. Greater value index: %d\n", index);

    // 13. Reuse one executor with different functions.
    ExecuteOperation("Add", 15, 5, Add);
    ExecuteOperation("Subtract", 15, 5, Subtract);
    ExecuteOperation("Multiply", 15, 5, Multiply);

    return 0;
}

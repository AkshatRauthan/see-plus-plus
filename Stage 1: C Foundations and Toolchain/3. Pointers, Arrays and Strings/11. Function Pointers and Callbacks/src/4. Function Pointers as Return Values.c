#include <stdio.h>
#include <stddef.h>

// A function pointer type for binary arithmetic operations.
typedef int (*BinaryOperation)(int, int);

// --------------------------------------------------
// Arithmetic functions.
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
// 1. Return a function pointer using typedef.
// --------------------------------------------------

BinaryOperation GetOperation(char operator) {
    switch (operator) {
        case '+':
            return Add;

        case '-':
            return Subtract;

        case '*':
            return Multiply;

        case '/':
            return Divide;

        default:
            return NULL;
    }
}

// --------------------------------------------------
// 2. Return a function pointer without typedef.
// --------------------------------------------------

int (*GetComparison(char choice))(int, int) {
    if (choice == 'e') {
        return Add; // Demonstrates the same compatible signature.
    }

    if (choice == 's') {
        return Subtract;
    }

    return NULL;
}

// --------------------------------------------------
// 3. Return a function pointer from a conditional.
// --------------------------------------------------

BinaryOperation GetDefaultOperation(int use_addition) {
    return use_addition ? Add : Multiply;
}

// --------------------------------------------------
// 4. Return a function pointer based on a range.
// --------------------------------------------------

BinaryOperation GetOperationByIndex(size_t index) {
    switch (index) {
        case 0:
            return Add;

        case 1:
            return Subtract;

        case 2:
            return Multiply;

        case 3:
            return Divide;

        default:
            return NULL;
    }
}

// --------------------------------------------------
// 5. Use a returned function pointer immediately.
// --------------------------------------------------

int CalculateWithOperator(int first, int second, char operator) {
    BinaryOperation operation = GetOperation(operator);

    if (operation == NULL) {
        printf("Error: Unsupported operator '%c'.\n", operator);
        return 0;
    }

    return operation(first, second);
}

int main(void) {
    // 1. Receive the Add function pointer.
    BinaryOperation operation = GetOperation('+');

    if (operation != NULL) {
        printf("1. Addition: %d\n", operation(10, 5));
    }

    // 2. Receive the Subtract function pointer.
    operation = GetOperation('-');

    if (operation != NULL) {
        printf("2. Subtraction: %d\n", operation(10, 5));
    }

    // 3. Receive the Multiply function pointer.
    operation = GetOperation('*');

    if (operation != NULL) {
        printf("3. Multiplication: %d\n", operation(10, 5));
    }

    // 4. Receive the Divide function pointer.
    operation = GetOperation('/');

    if (operation != NULL) {
        printf("4. Division: %d\n", operation(20, 5));
    }

    // 5. Request an unsupported operation.
    operation = GetOperation('%');

    printf("5. Unsupported operation: %s\n",
           operation == NULL ? "NULL" : "Available");

    // 6. Select an operation using a condition.
    operation = GetDefaultOperation(1);

    printf("6. Conditional selection: %d\n",
           operation(8, 2));

    // 7. Select a different operation.
    operation = GetDefaultOperation(0);

    printf("7. Alternative selection: %d\n",
           operation(8, 2));

    // 8. Return a function pointer using an index.
    operation = GetOperationByIndex(2);

    if (operation != NULL) {
        printf("8. Indexed selection: %d\n",
               operation(6, 7));
    }

    // 9. Use the returned pointer immediately.
    printf("9. Immediate invocation: %d\n",
           GetOperation('+')(100, 200));

    // 10. Return a function pointer without typedef.
    int (*selected)(int, int) = GetComparison('s');

    if (selected != NULL) {
        printf("10. Direct declaration: %d\n",
               selected(20, 5));
    }

    // 11. Use the calculator wrapper.
    printf("11. Calculator wrapper: %d\n",
           CalculateWithOperator(50, 10, '*'));

    // 12. Invalid operator through the wrapper.
    printf("12. Invalid operator result: %d\n",
           CalculateWithOperator(50, 10, '?'));

    return 0;
}

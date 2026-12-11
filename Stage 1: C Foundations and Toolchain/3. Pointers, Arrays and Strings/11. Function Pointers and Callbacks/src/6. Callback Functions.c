#include <stdio.h>
#include <stddef.h>

// --------------------------------------------------
// Callback type declarations.
// --------------------------------------------------

typedef void (*MessageCallback)(const char *);
typedef int (*BinaryCallback)(int, int);
typedef void (*ElementCallback)(int, size_t);

// --------------------------------------------------
// Callback implementations.
// --------------------------------------------------

void PrintMessage(const char *message) {
    printf("Message: %s\n", message);
}

void PrintWarning(const char *message) {
    printf("Warning: %s\n", message);
}

int Add(int first, int second) {
    return first + second;
}

int Multiply(int first, int second) {
    return first * second;
}

void PrintElement(int value, size_t index) {
    printf("Element %zu: %d\n", index, value);
}

void PrintElementSquare(int value, size_t index) {
    printf("Element %zu squared: %d\n", index, value * value);
}

// --------------------------------------------------
// 1. A function that invokes a message callback.
// --------------------------------------------------

void SendMessage(
    const char *message,
    MessageCallback callback
) {
    if (message == NULL || callback == NULL) {
        printf("SendMessage: Invalid argument.\n");
        return;
    }

    callback(message);
}

// --------------------------------------------------
// 2. A function that invokes an arithmetic callback.
// --------------------------------------------------

int Execute(
    int first,
    int second,
    BinaryCallback callback
) {
    if (callback == NULL) {
        printf("Execute: Callback is NULL.\n");
        return 0;
    }

    return callback(first, second);
}

// --------------------------------------------------
// 3. A function that invokes a callback for every element.
// --------------------------------------------------

void ForEach(
    const int numbers[],
    size_t count,
    ElementCallback callback
) {
    if (numbers == NULL || callback == NULL) {
        printf("ForEach: Invalid argument.\n");
        return;
    }

    for (size_t index = 0; index < count; index++) {
        callback(numbers[index], index);
    }
}

// --------------------------------------------------
// 4. A callback invoked after a calculation.
// --------------------------------------------------

void OnCalculationComplete(int result) {
    printf("Calculation completed. Result: %d\n", result);
}

void CalculateAndNotify(
    int first,
    int second,
    BinaryCallback operation,
    void (*completion)(int)
) {
    if (operation == NULL || completion == NULL) {
        printf("CalculateAndNotify: Invalid callback.\n");
        return;
    }

    int result = operation(first, second);

    // Notify the caller after completing the calculation.
    completion(result);
}

// --------------------------------------------------
// 5. A callback used for conditional processing.
// --------------------------------------------------

typedef int (*ConditionCallback)(int);

int IsEven(int number) {
    return number % 2 == 0;
}

int IsPositive(int number) {
    return number > 0;
}

void FilterAndPrint(
    const int numbers[],
    size_t count,
    ConditionCallback condition
) {
    if (numbers == NULL || condition == NULL) {
        printf("FilterAndPrint: Invalid argument.\n");
        return;
    }

    for (size_t index = 0; index < count; index++) {
        if (condition(numbers[index])) {
            printf("%d ", numbers[index]);
        }
    }

    printf("\n");
}

int main(void) {
    // 1. Pass a normal message callback.
    SendMessage("Hello from a callback!", PrintMessage);

    // 2. Pass a different callback.
    SendMessage("Something needs attention.", PrintWarning);

    // 3. Use an arithmetic callback.
    printf("3. Addition callback: %d\n",
           Execute(10, 20, Add));

    // 4. Change the callback without changing Execute.
    printf("4. Multiplication callback: %d\n",
           Execute(10, 20, Multiply));

    // 5. Pass NULL as a callback.
    printf("5. NULL callback result: %d\n",
           Execute(10, 20, NULL));

    // 6. Process an array using a callback.
    const int numbers[] = {10, 20, 30, 40, 50};
    const size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("6. Normal element callback:\n");
    ForEach(numbers, count, PrintElement);

    // 7. Process the same array differently.
    printf("7. Square callback:\n");
    ForEach(numbers, count, PrintElementSquare);

    // 8. Notify after a calculation.
    CalculateAndNotify(10, 5, Add, OnCalculationComplete);

    // 9. Notify after a different calculation.
    CalculateAndNotify(10, 5, Multiply, OnCalculationComplete);

    // 10. Filter even numbers.
    printf("10. Even numbers: ");
    FilterAndPrint(numbers, count, IsEven);

    // 11. Filter positive numbers.
    const int mixed_numbers[] = {-10, 0, 5, -3, 8, 12};
    const size_t mixed_count =
        sizeof(mixed_numbers) / sizeof(mixed_numbers[0]);

    printf("11. Positive numbers: ");
    FilterAndPrint(mixed_numbers, mixed_count, IsPositive);

    return 0;
}

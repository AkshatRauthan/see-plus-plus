#include <stdio.h>
#include <stddef.h>

// Represents a simple product.
typedef struct {
    int id;
    float price;
} Product;

// Read-only API: only inspects the product.
// The caller's structure cannot be modified through this parameter.
static void PrintProduct(const Product *product) {
    printf("Product ID: %d\n", product->id);
    printf("Price: %.2f\n", product->price);
}

// Mutable API: updates the product's price.
static void ApplyDiscount(Product *product, float percentage) {
    product->price -= product->price * (percentage / 100.0f);
}

// Read-only API: calculates the average of an array.
// The input data is not modified.
static double CalculateAverage(const int *values, size_t length) {
    if (length == 0) {
        return 0.0;
    }

    long sum = 0;

    for (size_t i = 0; i < length; i++) {
        sum += values[i];
    }

    return (double)sum / (double)length;
}

int main(void) {
    Product product = {
        .id = 101,
        .price = 1000.0f
    };

    int ratings[] = {4, 5, 3, 5, 4};

    size_t length = sizeof(ratings) / sizeof(ratings[0]);

    printf("Original product:\n");
    PrintProduct(&product);

    // Modify product through a function designed for mutation.
    ApplyDiscount(&product, 10.0f);

    printf("\nAfter discount:\n");
    PrintProduct(&product);

    // Calculate average without changing the ratings array.
    double average = CalculateAverage(ratings, length);

    printf("\nAverage rating: %.2f\n", average);

    return 0;
}

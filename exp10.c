#include <stdio.h>
#include <stdlib.h>

#define MAX_BITS 64 // Maximum number of bits to store

// Stack variables
int stack[MAX_BITS];
int top = -1;

// Push operation
void push(int bit) {
    if (top >= MAX_BITS - 1) {
        printf("Stack Overflow! Number is too large.\n");
        return;
    }
    stack[++top] = bit;
}

// Pop operation
int pop() {
    if (top == -1) {
        return -1; // Stack Underflow
    }
    return stack[top--];
}

// Check if stack is empty
int isEmpty() {
    return top == -1;
}

int main() {
    int decimalNumber, remainder;

    printf("=== Decimal to Binary Converter (Using Stack) ===\n");
    printf("Enter a positive decimal number: ");
    
    // Read the decimal number
    if (scanf("%d", &decimalNumber) != 1 || decimalNumber < 0) {
        printf("Invalid input. Please enter a positive integer.\n");
        return 1;
    }

    // Handle edge case for 0
    if (decimalNumber == 0) {
        printf("Binary Representation: 0\n");
        return 0;
    }

    int temp = decimalNumber;

    // Step 3: While N > 0, calculate remainder, push, and divide by 2
    while (temp > 0) {
        remainder = temp % 2;
        push(remainder);
        temp = temp / 2;
    }

    // Step 4: Pop and print to get reversed (correct) order
    printf("Binary Representation of %d is: ", decimalNumber);
    while (!isEmpty()) {
        printf("%d", pop());
    }
    printf("\n");

    return 0;
}
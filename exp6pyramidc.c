#include <stdio.h>
#include <stdlib.h>

void rightAngleNumbers(int rows) {
    printf("\n--- Right-Angle Triangle with Numbers ---\n");
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= i; j++) {
            printf("%d ", j);
        }
        printf("\n");
    }
}

void diamondNumbers(int n) {
    printf("\n--- Diamond Shape with Numbers ---\n");
    // Top half including middle row
    for (int i = 1; i <= n; i++) {
        // Print spaces
        for (int j = 1; j <= n - i; j++) {
            printf("  ");
        }
        // Print numbers
        for (int j = 1; j <= i; j++) {
            printf("%d   ", i); 
        }
        printf("\n");
    }
    // Bottom half
    for (int i = n - 1; i >= 1; i--) {
        // Print spaces
        for (int j = 1; j <= n - i; j++) {
            printf("  ");
        }
        // Print numbers
        for (int j = 1; j <= i; j++) {
            printf("%d   ", i);
        }
        printf("\n");
    }
}

void pyramidAsterisk(int rows) {
    printf("\n--- Pyramid with Asterisk ---\n");
    for (int i = 1; i <= rows; i++) {
        // Print spaces to align
        for (int space = 1; space <= rows - i; space++) {
            printf(" ");
        }
        // Print asterisks followed by space
        for (int j = 1; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void pyramidAlphabet(int rows) {
    printf("\n--- Pyramid using the Alphabet ---\n");
    for (int i = 1; i <= rows; i++) {
        // Print spaces to align
        for (int space = 1; space <= rows - i; space++) {
            printf("  ");
        }
        // Print ascending alphabet
        char ch = 'A';
        for (int j = 1; j <= i; j++) {
            printf("%c ", ch++);
        }
        // Print descending alphabet
        ch -= 2;
        for (int j = 1; j < i; j++) {
            printf("%c ", ch--);
        }
        printf("\n");
    }
}

int main() {
    int choice, rows;

    do {
        printf("\n=== Pattern Printing Menu ===\n");
        printf("1. Right-angle triangle with a number\n");
        printf("2. Diamond shape with numbers\n");
        printf("3. Pyramid with an asterisk\n");
        printf("4. Pyramid using the alphabet\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 4) {
            printf("Enter number of rows (e.g., 4 or 5): ");
            scanf("%d", &rows);
        }

        switch (choice) {
            case 1:
                rightAngleNumbers(rows);
                break;
            case 2:
                diamondNumbers(rows);
                break;
            case 3:
                pyramidAsterisk(rows);
                break;
            case 4:
                // Limit to 26 to avoid exceeding ASCII alphabet bounds
                if (rows > 26) {
                    printf("Row limit for alphabets is 26. Setting rows to 26.\n");
                    rows = 26;
                }
                pyramidAlphabet(rows);
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
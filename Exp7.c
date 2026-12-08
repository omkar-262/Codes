#include <stdio.h>
#include <string.h>

#define MAX_NAMES 100
#define MAX_LEN 50

// Function prototypes
int linearSearch(char arr[][MAX_LEN], int n, char target[]);
int binarySearch(char arr[][MAX_LEN], int n, char target[]);
void sortNames(char arr[][MAX_LEN], int n);
void displayNames(char arr[][MAX_LEN], int n);

int main() {
    char names[MAX_NAMES][MAX_LEN];
    char target[MAX_LEN];
    int n, choice, result;

    printf("=== Name Search System (Sequential & Binary) ===\n");
    printf("Enter the number of names to store: ");
    scanf("%d", &n);
    getchar(); // Clear the newline character from the buffer

    printf("Enter the %d names:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Name %d: ", i + 1);
        fgets(names[i], MAX_LEN, stdin);
        names[i][strcspn(names[i], "\n")] = 0; // Remove trailing newline
    }

    do {
        printf("\n--- Search Menu ---\n");
        printf("1. Display Current Directory\n");
        printf("2. Linear (Sequential) Search\n");
        printf("3. Binary Search (Automatically sorts data first)\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                displayNames(names, n);
                break;
            case 2:
                printf("Enter name to search using Linear Search: ");
                fgets(target, MAX_LEN, stdin);
                target[strcspn(target, "\n")] = 0;
                
                result = linearSearch(names, n, target);
                if (result != -1) {
                    printf("Result: Name '%s' found at index %d (Position %d).\n", target, result, result + 1);
                } else {
                    printf("Result: Name '%s' not found in the directory.\n", target);
                }
                break;
            case 3:
                // Binary search requires sorted data
                sortNames(names, n);
                printf("\nDirectory has been sorted alphabetically for Binary Search.\n");
                displayNames(names, n);
                
                printf("Enter name to search using Binary Search: ");
                fgets(target, MAX_LEN, stdin);
                target[strcspn(target, "\n")] = 0;
                
                result = binarySearch(names, n, target);
                if (result != -1) {
                    printf("Result: Name '%s' found at index %d (Position %d) in the sorted array.\n", target, result, result + 1);
                } else {
                    printf("Result: Name '%s' not found in the directory.\n", target);
                }
                break;
            case 4:
                printf("Exiting search system...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Linear Search Implementation
int linearSearch(char arr[][MAX_LEN], int n, char target[]) {
    for (int i = 0; i < n; i++) {
        // Compare each element with target
        if (strcmp(arr[i], target) == 0) {
            return i; // Return index if found
        }
    }
    return -1; // Return -1 if not found
}

// Binary Search Implementation
int binarySearch(char arr[][MAX_LEN], int n, char target[]) {
    int low = 0;
    int high = n - 1;
    
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(arr[mid], target);
        
        if (cmp == 0) {
            return mid; // Target found
        }
        if (cmp < 0) {
            // Target is greater, ignore left half
            low = mid + 1;
        } else {
            // Target is smaller, ignore right half
            high = mid - 1;
        }
    }
    return -1; // Target not found
}

// Helper function to sort names alphabetically using Bubble Sort
void sortNames(char arr[][MAX_LEN], int n) {
    char temp[MAX_LEN];
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j], arr[j + 1]) > 0) {
                strcpy(temp, arr[j]);
                strcpy(arr[j], arr[j + 1]);
                strcpy(arr[j + 1], temp);
            }
        }
    }
}

// Helper function to display names
void displayNames(char arr[][MAX_LEN], int n) {
    printf("Current Directory:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] %s\n", i, arr[i]);
    }
}
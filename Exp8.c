#include <stdio.h>

#define MAX_PRODUCTS 100

// Function prototypes
void displayArray(float arr[], int n);
void copyArray(float source[], float dest[], int n);
void bubbleSort(float arr[], int n);
void selectionSort(float arr[], int n);
void insertionSort(float arr[], int n);

int main() {
    float originalPrices[MAX_PRODUCTS];
    float workingPrices[MAX_PRODUCTS];
    int n, choice;

    printf("=== Product Price Sorting System ===\n");
    printf("Enter the number of products: ");
    scanf("%d", &n);

    printf("Enter the prices of the %d products:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Price %d: ", i + 1);
        scanf("%f", &originalPrices[i]);
    }

    do {
        printf("\n--- Sorting Menu ---\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Copy original array to working array so multiple sorts can be tested on the same data
        copyArray(originalPrices, workingPrices, n);

        switch (choice) {
            case 1:
                printf("\nSorting using Bubble Sort...\n");
                bubbleSort(workingPrices, n);
                printf("Sorted Prices: ");
                displayArray(workingPrices, n);
                break;
            case 2:
                printf("\nSorting using Selection Sort...\n");
                selectionSort(workingPrices, n);
                printf("Sorted Prices: ");
                displayArray(workingPrices, n);
                break;
            case 3:
                printf("\nSorting using Insertion Sort...\n");
                insertionSort(workingPrices, n);
                printf("Sorted Prices: ");
                displayArray(workingPrices, n);
                break;
            case 4:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void displayArray(float arr[], int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("]\n");
}

void copyArray(float source[], float dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}

// Bubble Sort Algorithm
void bubbleSort(float arr[], int n) {
    float temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Selection Sort Algorithm
void selectionSort(float arr[], int n) {
    int minIndex;
    float temp;
    for (int i = 0; i < n - 1; i++) {
        minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        // Swap if minIndex changed
        if (minIndex != i) {
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

// Insertion Sort Algorithm
void insertionSort(float arr[], int n) {
    float key;
    int j;
    for (int i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        // Move elements greater than key to one position ahead
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}
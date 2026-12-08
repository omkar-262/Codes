#include <stdio.h>
#include <stdlib.h>

#define MAX 5 // Maximum capacity for stack/queue

// Stack Variables
int stack[MAX];
int top = -1;

// Queue Variables
int queue[MAX];
int front = -1;
int rear = -1;

// Stack Functions (LIFO)
void push() {
    int packageID;
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot stack more packages.\n");
    } else {
        printf("Enter Package ID to stack: ");
        scanf("%d", &packageID);
        top++;
        stack[top] = packageID;
        printf("Package %d pushed to stack.\n", packageID);
    }
}

void pop() {
    if (top == -1) {
        printf("Stack Underflow! No packages to pop.\n");
    } else {
        printf("Package %d popped from stack.\n", stack[top]);
        top--;
    }
}

void displayStack() {
    if (top == -1) {
        printf("The package stack is empty.\n");
    } else {
        printf("Current Package Stack (Top to Bottom):\n");
        for (int i = top; i >= 0; i--) {
            printf("| Package %4d |\n", stack[i]);
        }
        printf("--------------\n");
    }
}

// Queue Functions (FIFO)
void enqueue() {
    int packageID;
    if (rear == MAX - 1) {
        printf("Queue is Full! Cannot queue more packages.\n");
    } else {
        if (front == -1) front = 0; // Initialize front if first element
        printf("Enter Package ID to queue: ");
        scanf("%d", &packageID);
        rear++;
        queue[rear] = packageID;
        printf("Package %d added to queue.\n", packageID);
    }
}

void dequeue() {
    if (front == -1 || front > rear) {
        printf("Queue is Empty! No packages to dequeue.\n");
        front = -1; // Reset queue
        rear = -1;
    } else {
        printf("Package %d dequeued.\n", queue[front]);
        front++;
    }
}

void displayQueue() {
    if (front == -1 || front > rear) {
        printf("The package queue is empty.\n");
    } else {
        printf("Current Package Queue (Front to Rear): ");
        for (int i = front; i <= rear; i++) {
            printf("[%d] ", queue[i]);
        }
        printf("\n");
    }
}

int main() {
    int mainChoice, subChoice;

    do {
        printf("\n=== Post Office Parcel Handling System ===\n");
        printf("1. Stack Model (LIFO - Packages Stacked)\n");
        printf("2. Queue Model (FIFO - Packages Queued)\n");
        printf("3. Exit\n");
        printf("Choose handling model: ");
        scanf("%d", &mainChoice);

        switch (mainChoice) {
            case 1:
                do {
                    printf("\n--- Stack Menu ---\n");
                    printf("1. Push Package\n2. Pop Package\n3. Display Stack\n4. Back to Main Menu\n");
                    printf("Enter choice: ");
                    scanf("%d", &subChoice);
                    switch (subChoice) {
                        case 1: push(); break;
                        case 2: pop(); break;
                        case 3: displayStack(); break;
                        case 4: break;
                        default: printf("Invalid choice.\n");
                    }
                } while (subChoice != 4);
                break;
            case 2:
                do {
                    printf("\n--- Queue Menu ---\n");
                    printf("1. Enqueue Package\n2. Dequeue Package\n3. Display Queue\n4. Back to Main Menu\n");
                    printf("Enter choice: ");
                    scanf("%d", &subChoice);
                    switch (subChoice) {
                        case 1: enqueue(); break;
                        case 2: dequeue(); break;
                        case 3: displayQueue(); break;
                        case 4: break;
                        default: printf("Invalid choice.\n");
                    }
                } while (subChoice != 4);
                break;
            case 3:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid selection! Try again.\n");
        }
    } while (mainChoice != 3);

    return 0;
}
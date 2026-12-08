#include <stdio.h>
#include <stdlib.h>

// Node structure for linked list
struct Node {
    int data;
    struct Node* next;
};

// Global pointers for Stack
struct Node* top = NULL;

// Global pointers for Queue
struct Node* front = NULL;
struct Node* rear = NULL;

// --- Stack Operations (LIFO) ---

void push() {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Heap Overflow! Cannot allocate memory.\n");
        return;
    }
    printf("Enter value to push: ");
    scanf("%d", &newNode->data);
    
    // Point new node's link to current top, then update top
    newNode->next = top;
    top = newNode;
    printf("%d pushed to stack.\n", newNode->data);
}

void pop() {
    if (top == NULL) {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }
    // Store top in temp, move top to next, free temp memory
    struct Node* temp = top;
    printf("%d popped from stack.\n", temp->data);
    top = top->next;
    free(temp);
}

void displayStack() {
    if (top == NULL) {
        printf("Stack is empty.\n");
        return;
    }
    struct Node* temp = top;
    printf("Stack (Top to Bottom): ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// --- Queue Operations (FIFO) ---

void enqueue() {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Heap Overflow! Cannot allocate memory.\n");
        return;
    }
    printf("Enter value to enqueue: ");
    scanf("%d", &newNode->data);
    newNode->next = NULL;

    // Insert at rear
    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    printf("%d enqueued to queue.\n", newNode->data);
}

void dequeue() {
    if (front == NULL) {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }
    // Remove from front
    struct Node* temp = front;
    printf("%d dequeued from queue.\n", temp->data);
    front = front->next;
    
    if (front == NULL) {
        rear = NULL; // Reset rear if queue becomes empty
    }
    free(temp);
}

void displayQueue() {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    struct Node* temp = front;
    printf("Queue (Front to Rear): ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// --- Main Menu ---
int main() {
    int mainChoice, subChoice;

    do {
        printf("\n=== Dynamic Data Structures (Linked List) ===\n");
        printf("1. Stack Operations (LIFO)\n");
        printf("2. Queue Operations (FIFO)\n");
        printf("3. Exit\n");
        printf("Choose data structure to use: ");
        scanf("%d", &mainChoice);

        switch (mainChoice) {
            case 1:
                do {
                    printf("\n--- Dynamic Stack Menu ---\n");
                    printf("1. Push\n2. Pop\n3. Display\n4. Back to Main Menu\n");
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
                    printf("\n--- Dynamic Queue Menu ---\n");
                    printf("1. Enqueue (Add)\n2. Dequeue (Delete)\n3. Display\n4. Back to Main Menu\n");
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
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid selection! Try again.\n");
        }
    } while (mainChoice != 3);

    return 0;
}
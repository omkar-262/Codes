#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for the text editor lines
struct Node {
    char text[256];
    struct Node* next;
};

// Function Prototypes
void insertFront(struct Node** head, char* newText);
void insertEnd(struct Node** head, char* newText);
void insertMiddle(struct Node** head, char* newText, int position);
void deleteFront(struct Node** head);
void deleteEnd(struct Node** head);
void deleteMiddle(struct Node** head, int position);
void display(struct Node* head);
void displayReverse(struct Node* head);
void reverseList(struct Node** head);

// Helper function to clear input buffer and get string
void getInputText(char* buffer) {
    printf("Enter line of text: ");
    getchar(); // clear newline from previous scanf
    fgets(buffer, 256, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove trailing newline
}

int main() {
    struct Node* head = NULL;
    int choice, pos;
    char buffer[256];

    do {
        printf("\n=== Text Editor Simulator (Singly Linked List) ===\n");
        printf("1. Insert line at Front\n");
        printf("2. Insert line at End\n");
        printf("3. Insert line at Middle (Position)\n");
        printf("4. Delete line at Front\n");
        printf("5. Delete line at End\n");
        printf("6. Delete line at Middle (Position)\n");
        printf("7. Display normal text\n");
        printf("8. Display text in reverse\n");
        printf("9. Reverse the entire list\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getInputText(buffer);
                insertFront(&head, buffer);
                break;
            case 2:
                getInputText(buffer);
                insertEnd(&head, buffer);
                break;
            case 3:
                printf("Enter position (1-based index): ");
                scanf("%d", &pos);
                getInputText(buffer);
                insertMiddle(&head, buffer, pos);
                break;
            case 4:
                deleteFront(&head);
                break;
            case 5:
                deleteEnd(&head);
                break;
            case 6:
                printf("Enter position to delete (1-based index): ");
                scanf("%d", &pos);
                deleteMiddle(&head, pos);
                break;
            case 7:
                printf("\n--- Document ---\n");
                display(head);
                printf("----------------\n");
                break;
            case 8:
                printf("\n--- Document (Reversed Display) ---\n");
                displayReverse(head);
                printf("\n-----------------------------------\n");
                break;
            case 9:
                reverseList(&head);
                printf("List reversed successfully.\n");
                break;
            case 10:
                printf("Exiting text editor...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 10);

    return 0;
}

void insertFront(struct Node** head, char* newText) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->text, newText);
    newNode->next = *head;
    *head = newNode;
    printf("Line inserted at front.\n");
}

void insertEnd(struct Node** head, char* newText) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    struct Node* temp = *head;
    strcpy(newNode->text, newText);
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        printf("Line inserted at end (first line).\n");
        return;
    }
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("Line inserted at end.\n");
}

void insertMiddle(struct Node** head, char* newText, int position) {
    if (position == 1) {
        insertFront(head, newText);
        return;
    }
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->text, newText);
    struct Node* temp = *head;
    
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Position out of bounds. Inserting at end instead.\n");
        insertEnd(head, newText);
        free(newNode);
    } else {
        newNode->next = temp->next;
        temp->next = newNode;
        printf("Line inserted at position %d.\n", position);
    }
}

void deleteFront(struct Node** head) {
    if (*head == NULL) {
        printf("Document is empty.\n");
        return;
    }
    struct Node* temp = *head;
    *head = temp->next;
    free(temp);
    printf("First line deleted.\n");
}

void deleteEnd(struct Node** head) {
    if (*head == NULL) {
        printf("Document is empty.\n");
        return;
    }
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        printf("Last line deleted.\n");
        return;
    }
    struct Node* temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    free(temp->next);
    temp->next = NULL;
    printf("Last line deleted.\n");
}

void deleteMiddle(struct Node** head, int position) {
    if (*head == NULL) {
        printf("Document is empty.\n");
        return;
    }
    if (position == 1) {
        deleteFront(head);
        return;
    }
    struct Node* temp = *head;
    struct Node* prev = NULL;
    
    for (int i = 1; i < position && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Position out of bounds.\n");
    } else {
        prev->next = temp->next;
        free(temp);
        printf("Line at position %d deleted.\n", position);
    }
}

void display(struct Node* head) {
    if (head == NULL) {
        printf("(Empty Document)\n");
        return;
    }
    struct Node* temp = head;
    int lineNum = 1;
    while (temp != NULL) {
        printf("%d: %s\n", lineNum++, temp->text);
        temp = temp->next;
    }
}

void displayReverse(struct Node* head) {
    if (head == NULL) return;
    displayReverse(head->next);
    printf("%s\n", head->text); // Prints on the way back up the call stack
}

void reverseList(struct Node** head) {
    struct Node* prev = NULL;
    struct Node* current = *head;
    struct Node* next = NULL;
    
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *head = prev;
}
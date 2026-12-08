#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

// Structure definition as per SPPU manual guidelines
typedef struct student {
    int roll;
    char name[20];
    char div;
    float marks; // Added to support "sorting based on performance"
} stud;

// Function Prototypes
void createDatabase(stud db[], int *n);
void displayDatabase(stud db[], int n);
void searchRecord(stud db[], int n);
void modifyRecord(stud db[], int n);
void appendRecord(stud db[], int *n);
void sortDatabase(stud db[], int n);

int main() {
    stud database[MAX_STUDENTS];
    int n = 0; // Current number of students
    int choice;

    do {
        printf("\n=== Student Result Management System ===\n");
        printf("1. Create a database\n");
        printf("2. Display the database\n");
        printf("3. Search for record in database\n");
        printf("4. Modify existing record in database\n");
        printf("5. Append record in database\n");
        printf("6. Sort the database on the basis of performance\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createDatabase(database, &n);
                break;
            case 2:
                displayDatabase(database, n);
                break;
            case 3:
                searchRecord(database, n);
                break;
            case 4:
                modifyRecord(database, n);
                break;
            case 5:
                appendRecord(database, &n);
                break;
            case 6:
                sortDatabase(database, n);
                break;
            case 7:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}

void createDatabase(stud db[], int *n) {
    printf("Enter the number of students to create database: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        printf("\nEnter details for student %d\n", i + 1);
        printf("Roll Number: ");
        scanf("%d", &db[i].roll);
        printf("Name: ");
        scanf(" %[^\n]s", db[i].name); // Reads string with spaces
        printf("Division: ");
        scanf(" %c", &db[i].div); // Space before %c clears the newline buffer
        printf("Marks (Performance): ");
        scanf("%f", &db[i].marks);
    }
    printf("Database created successfully!\n");
}

void displayDatabase(stud db[], int n) {
    if (n == 0) {
        printf("Database is empty!\n");
        return;
    }
    printf("\n--------------------------------------------------\n");
    printf("%-10s %-20s %-10s %-10s\n", "Roll No", "Name", "Division", "Marks");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-10d %-20s %-10c %-10.2f\n", db[i].roll, db[i].name, db[i].div, db[i].marks);
    }
    printf("--------------------------------------------------\n");
}

void searchRecord(stud db[], int n) {
    int key, found = 0;
    printf("Enter Roll Number to search: ");
    scanf("%d", &key);

    for (int i = 0; i < n; i++) {
        if (db[i].roll == key) {
            printf("\nRecord Found!\n");
            printf("Roll No: %d\nName: %s\nDivision: %c\nMarks: %.2f\n", 
                   db[i].roll, db[i].name, db[i].div, db[i].marks);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Record with Roll Number %d not found.\n", key);
    }
}

void modifyRecord(stud db[], int n) {
    int key, found = 0;
    printf("Enter Roll Number to modify: ");
    scanf("%d", &key);

    for (int i = 0; i < n; i++) {
        if (db[i].roll == key) {
            printf("\nRecord Found! Enter new details:\n");
            printf("New Name: ");
            scanf(" %[^\n]s", db[i].name);
            printf("New Division: ");
            scanf(" %c", &db[i].div);
            printf("New Marks: ");
            scanf("%f", &db[i].marks);
            printf("Record updated successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Record with Roll Number %d not found.\n", key);
    }
}

void appendRecord(stud db[], int *n) {
    if (*n >= MAX_STUDENTS) {
        printf("Database is full! Cannot append.\n");
        return;
    }
    printf("\nEnter details for new student\n");
    printf("Roll Number: ");
    scanf("%d", &db[*n].roll);
    printf("Name: ");
    scanf(" %[^\n]s", db[*n].name);
    printf("Division: ");
    scanf(" %c", &db[*n].div);
    printf("Marks (Performance): ");
    scanf("%f", &db[*n].marks);
    
    (*n)++;
    printf("Record appended successfully!\n");
}

void sortDatabase(stud db[], int n) {
    stud temp;
    // Bubble sort based on performance (marks) in descending order
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (db[j].marks < db[j + 1].marks) {
                temp = db[j];
                db[j] = db[j + 1];
                db[j + 1] = temp;
            }
        }
    }
    printf("Database sorted successfully based on performance!\n");
}
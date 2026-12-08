#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for the Binary Search Tree
struct Node {
    char name[100];
    struct Node* left;
    struct Node* right;
};

// Function to create a new BST node
struct Node* createNode(char* name) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->name, name);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to insert a name into the BST
struct Node* insert(struct Node* root, char* name) {
    if (root == NULL) {
        return createNode(name);
    }
    
    // Compare names alphabetically using strcmp
    if (strcmp(name, root->name) < 0) {
        root->left = insert(root->left, name);
    } else if (strcmp(name, root->name) > 0) {
        root->right = insert(root->right, name);
    } else {
        printf("Name '%s' already exists in the directory (No duplicates allowed).\n", name);
    }
    return root;
}

// Function to search for a specific name
struct Node* search(struct Node* root, char* key) {
    if (root == NULL || strcmp(root->name, key) == 0) {
        return root;
    }
    if (strcmp(key, root->name) < 0) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// Recursive In-order Traversal (Left, Root, Right)
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%s -> ", root->name);
        inorder(root->right);
    }
}

// Recursive Pre-order Traversal (Root, Left, Right)
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%s -> ", root->name);
        preorder(root->left);
        preorder(root->right);
    }
}

// Recursive Post-order Traversal (Left, Right, Root)
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%s -> ", root->name);
    }
}

int main() {
    struct Node* root = NULL;
    int choice;
    char buffer[100];
    struct Node* result;

    do {
        printf("\n=== Online Directory System (BST) ===\n");
        printf("1. Add Name to Directory (Create BST)\n");
        printf("2. Search for a Name\n");
        printf("3. Display In-order Traversal\n");
        printf("4. Display Pre-order Traversal\n");
        printf("5. Display Post-order Traversal\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from buffer

        switch (choice) {
            case 1:
                printf("Enter name to add: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0; // Remove newline
                root = insert(root, buffer);
                printf("'%s' added successfully (if not duplicate).\n", buffer);
                break;
            case 2:
                printf("Enter name to search: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                result = search(root, buffer);
                if (result != NULL) {
                    printf("\nResult: Name '%s' FOUND in the directory.\n", result->name);
                } else {
                    printf("\nResult: Name '%s' NOT FOUND.\n", buffer);
                }
                break;
            case 3:
                printf("\nIn-order Traversal (Sorted Directory): \n");
                inorder(root);
                printf("END\n");
                break;
            case 4:
                printf("\nPre-order Traversal: \n");
                preorder(root);
                printf("END\n");
                break;
            case 5:
                printf("\nPost-order Traversal: \n");
                postorder(root);
                printf("END\n");
                break;
            case 6:
                printf("Exiting Directory System...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
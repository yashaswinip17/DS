#include <stdio.h>
#include <stdlib.h>

// Define the structure of a node
struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

// Helper function to allocate memory and create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("\n[Error] Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// a. Create a linked list with 'n' nodes
void createList(int n) {
    int value;
    struct Node *newNode, *temp;

    // Free existing nodes if recreating the list
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    for (int i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        scanf("%d", &value);
        newNode = createNode(value);

        if (head == NULL) {
            head = newNode;
            temp = head;
        } else {
            temp->next = newNode;
            temp = temp->next;
        }
    }
    printf("\nLinked list created successfully with %d nodes.\n", n);
}

// b(i). Delete the first element
void deleteFirst() {
    if (head == NULL) {
        printf("\n[Error] List is empty! Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;
    head = head->next;
    printf("\nDeleted first element: %d\n", temp->data);
    free(temp);
}

// b(ii). Delete a specified element (by value)
void deleteSpecified(int key) {
    if (head == NULL) {
        printf("\n[Error] List is empty! Cannot search for %d.\n", key);
        return;
    }

    struct Node *temp = head, *prev = NULL;

    // Case 1: The head node itself holds the key to be deleted
    if (temp != NULL && temp->data == key) {
        head = temp->next;
        printf("\nDeleted element %d from the list.\n", key);
        free(temp);
        return;
    }

    // Case 2: Search for the key, keeping track of the previous node
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    // If the key was not present in the list
    if (temp == NULL) {
        printf("\n[Error] Element %d not found in the list.\n", key);
        return;
    }

    // Unlink the node from the linked list and free memory
    prev->next = temp->next;
    printf("\nDeleted element %d from the list.\n", key);
    free(temp);
}

// b(iii). Delete the last element
void deleteLast() {
    if (head == NULL) {
        printf("\n[Error] List is empty! Nothing to delete.\n");
        return;
    }

    // If there is only one node in the list
    if (head->next == NULL) {
        printf("\nDeleted last element: %d\n", head->data);
        free(head);
        head = NULL;
        return;
    }

    struct Node *temp = head, *prev = NULL;
    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }

    prev->next = NULL;
    printf("\nDeleted last element: %d\n", temp->data);
    free(temp);
}

// c. Display the contents of the linked list
void display() {
    if (head == NULL) {
        printf("\nThe linked list is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("\nLinked List contents:\n");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, n, key;

    while (1) {
        printf("\n--- Singly Linked List Deletion Menu ---\n");
        printf("1. Create Linked List\n");
        printf("2. Delete First Element\n");
        printf("3. Delete Specified Element\n");
        printf("4. Delete Last Element\n");
        printf("5. Display List\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the number of nodes to create: ");
                scanf("%d", &n);
                if (n > 0) {
                    createList(n);
                } else {
                    printf("\nNumber of nodes must be greater than 0.\n");
                }
                break;
            case 2:
                deleteFirst();
                break;
            case 3:
                printf("Enter the element value to delete: ");
                scanf("%d", &key);
                deleteSpecified(key);
                break;
            case 4:
                deleteLast();
                break;
            case 5:
                display();
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 6.\n");
        }
    }

    return 0;
}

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

    // Clear existing list if recreating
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

// b(i). Insert a node at the first position (beginning)
void insertAtFirst(int value) {
    struct Node* newNode = createNode(value);
    newNode->next = head;
    head = newNode;
    printf("\nInserted %d at the beginning.\n", value);
}

// b(ii). Insert a node at any given position (1-based indexing)
void insertAtPosition(int value, int pos) {
    if (pos < 1) {
        printf("\n[Error] Invalid position! Position must be >= 1.\n");
        return;
    }

    if (pos == 1) {
        insertAtFirst(value);
        return;
    }

    struct Node* temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n[Error] Position %d is out of bounds.\n", pos);
    } else {
        struct Node* newNode = createNode(value);
        newNode->next = temp->next;
        temp->next = newNode;
        printf("\nInserted %d at position %d.\n", value, pos);
    }
}

// b(iii). Insert a node at the end of the list
void insertAtEnd(int value) {
    struct Node* newNode = createNode(value);

    if (head == NULL) {
        head = newNode;
    } else {
        struct Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    printf("\nInserted %d at the end.\n", value);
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
    int choice, n, value, pos;

    while (1) {
        printf("\n--- Singly Linked List Menu ---\n");
        printf("1. Create Linked List\n");
        printf("2. Insert at First Position\n");
        printf("3. Insert at Any Position\n");
        printf("4. Insert at End\n");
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
                printf("Enter value to insert at first position: ");
                scanf("%d", &value);
                insertAtFirst(value);
                break;
            case 3:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                printf("Enter position (1-based): ");
                scanf("%d", &pos);
                insertAtPosition(value, pos);
                break;
            case 4:
                printf("Enter value to insert at end: ");
                scanf("%d", &value);
                insertAtEnd(value);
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

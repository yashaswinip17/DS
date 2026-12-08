#include <stdio.h>
#include <stdlib.h>

// Define the structure of a doubly linked list node
struct Node {
    int data;
    struct Node* prev;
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
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// a. Create a doubly linked list with 'n' nodes
void createList(int n) {
    int value;
    struct Node *newNode, *temp;

    // Free existing list if recreating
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
            newNode->prev = temp;
            temp = newNode;
        }
    }
    printf("\nDoubly linked list created successfully with %d nodes.\n", n);
}

// b. Insert a new node to the left of a node containing 'targetKey'
void insertLeft(int targetKey, int newValue) {
    if (head == NULL) {
        printf("\n[Error] List is empty! Cannot find node %d.\n", targetKey);
        return;
    }

    struct Node* temp = head;
    while (temp != NULL && temp->data != targetKey) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n[Error] Node with value %d not found in the list.\n", targetKey);
        return;
    }

    struct Node* newNode = createNode(newValue);

    // Case 1: Inserting to the left of the head node
    if (temp == head) {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    // Case 2: Inserting to the left of any middle or tail node
    else {
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    printf("\nInserted %d to the left of %d.\n", newValue, targetKey);
}

// c. Delete a node based on a specific value
void deleteByValue(int key) {
    if (head == NULL) {
        printf("\n[Error] List is empty! Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;
    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n[Error] Node with value %d not found in the list.\n", key);
        return;
    }

    // Case 1: Deleting the head node
    if (temp == head) {
        head = temp->next;
        if (head != NULL) {
            head->prev = NULL;
        }
    }
    // Case 2: Deleting a middle or tail node
    else {
        temp->prev->next = temp->next;
        if (temp->next != NULL) {
            temp->next->prev = temp->prev;
        }
    }

    printf("\nDeleted node with value %d.\n", key);
    free(temp);
}

// d. Display the contents of the doubly linked list
void display() {
    if (head == NULL) {
        printf("\nThe doubly linked list is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("\nDoubly Linked List contents:\nNULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, n, value, target;

    while (1) {
        printf("\n--- Doubly Linked List Menu ---\n");
        printf("1. Create Doubly Linked List\n");
        printf("2. Insert New Node to the Left of a Node\n");
        printf("3. Delete Node by Specific Value\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes to create: ");
                scanf("%d", &n);
                if (n > 0) {
                    createList(n);
                } else {
                    printf("\nNumber of nodes must be greater than 0.\n");
                }
                break;
            case 2:
                printf("Enter the value of the existing target node: ");
                scanf("%d", &target);
                printf("Enter the new value to insert to its left: ");
                scanf("%d", &value);
                insertLeft(target, value);
                break;
            case 3:
                printf("Enter the value of the node to delete: ");
                scanf("%d", &value);
                deleteByValue(value);
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 5.\n");
        }
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

// Define the structure of a node
struct Node {
    int data;
    struct Node* next;
};

// Pointers for Stack and Queue
struct Node* top = NULL;   // Stack top pointer
struct Node* front = NULL; // Queue front pointer
struct Node* rear = NULL;  // Queue rear pointer

// Helper function to allocate memory and create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("\n[Error] Memory allocation failed (Overflow)!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

/* ================= STACK OPERATIONS (LIFO) ================= */

// Push: Insert at the beginning of the linked list
void push(int value) {
    struct Node* newNode = createNode(value);
    newNode->next = top;
    top = newNode;
    printf("\nPushed %d onto the Stack.\n", value);
}

// Pop: Delete from the beginning of the linked list
void pop() {
    if (top == NULL) {
        printf("\n[Error] Stack Underflow! Cannot pop, the stack is empty.\n");
        return;
    }
    struct Node* temp = top;
    printf("\nPopped %d from the Stack.\n", temp->data);
    top = top->next;
    free(temp);
}

// Display Stack elements from top to bottom
void displayStack() {
    if (top == NULL) {
        printf("\nThe Stack is currently empty.\n");
        return;
    }
    struct Node* temp = top;
    printf("\nStack elements (top to bottom):\n");
    while (temp != NULL) {
        printf("| %d |\n", temp->data);
        temp = temp->next;
    }
    printf("-----\n");
}

/* ================= QUEUE OPERATIONS (FIFO) ================= */

// Enqueue (Insert): Insert at the end of the linked list
void enqueue(int value) {
    struct Node* newNode = createNode(value);
    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    printf("\nInserted %d into the Queue.\n", value);
}

// Dequeue (Delete): Delete from the beginning of the linked list
void dequeue() {
    if (front == NULL) {
        printf("\n[Error] Queue Underflow! Cannot delete, the queue is empty.\n");
        return;
    }
    struct Node* temp = front;
    printf("\nDeleted %d from the Queue.\n", temp->data);
    front = front->next;

    // If the queue becomes empty, reset rear to NULL as well
    if (front == NULL) {
        rear = NULL;
    }
    free(temp);
}

// Display Queue elements from front to rear
void displayQueue() {
    if (front == NULL) {
        printf("\nThe Queue is currently empty.\n");
        return;
    }
    struct Node* temp = front;
    printf("\nQueue elements (front to rear):\n");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* ================= MAIN MENU ================= */

int main() {
    int choice, value;

    while (1) {
        printf("\n=== Linked List: Stack & Queue Simulation ===\n");
        printf("1. Stack: Push\n");
        printf("2. Stack: Pop\n");
        printf("3. Stack: Display\n");
        printf("4. Queue: Insert (Enqueue)\n");
        printf("5. Queue: Delete (Dequeue)\n");
        printf("6. Queue: Display\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                displayStack();
                break;
            case 4:
                printf("Enter value to insert into queue: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            case 5:
                dequeue();
                break;
            case 6:
                displayQueue();
                break;
            case 7:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 7.\n");
        }
    }

    return 0;
}

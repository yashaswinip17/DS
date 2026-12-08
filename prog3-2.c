#include <stdio.h>
#include <stdlib.h>

#define MAX 5 // Maximum capacity of the circular queue

int cqueue[MAX];
int front = -1;
int rear = -1;

// Function to insert an element into the circular queue
void insert(int value) {
    // Check for overflow: next position of rear is front
    if ((rear + 1) % MAX == front) {
        printf("\n[Error] Queue Overflow! Cannot insert %d, the circular queue is full.\n", value);
        return;
    }

    // If inserting the first element
    if (front == -1) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % MAX;
    }

    cqueue[rear] = value;
    printf("\nInserted %d into the circular queue.\n", value);
}

// Function to delete an element from the circular queue
void deleteElement() {
    // Check for empty queue
    if (front == -1) {
        printf("\n[Error] Queue Empty! Cannot delete, the circular queue is empty.\n");
        return;
    }

    printf("\nDeleted %d from the circular queue.\n", cqueue[front]);

    // If only one element was present, reset queue to empty state
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

// Function to display all elements in the circular queue
void display() {
    if (front == -1) {
        printf("\nThe circular queue is currently empty.\n");
        return;
    }

    printf("\nCircular Queue elements (front to rear):\n");
    int i = front;
    while (1) {
        printf("%d  ", cqueue[i]);
        if (i == rear) {
            break;
        }
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Circular Queue Operations Menu ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;
            case 2:
                deleteElement();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 4.\n");
        }
    }

    return 0;
}

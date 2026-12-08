#include <stdio.h>
#include <stdlib.h>

#define MAX 5 // Maximum capacity of the queue

int queue[MAX];
int front = -1;
int rear = -1;

// Function to insert an element at the rear of the queue
void insert(int value) {
    if (rear == MAX - 1) {
        printf("\n[Error] Queue Overflow! Cannot insert %d, the queue is full.\n", value);
    } else {
        if (front == -1) {
            front = 0; // Set front to 0 when inserting the first element
        }
        rear++;
        queue[rear] = value;
        printf("\nInserted %d into the queue.\n", value);
    }
}

// Function to delete an element from the front of the queue
void deleteElement() {
    if (front == -1 || front > rear) {
        printf("\n[Error] Queue Empty! Cannot delete, the queue is empty.\n");
    } else {
        printf("\nDeleted %d from the queue.\n", queue[front]);
        front++;

        // Reset pointers when the last element is deleted
        if (front > rear) {
            front = -1;
            rear = -1;
        }
    }
}

// Function to display all elements in the queue
void display() {
    if (front == -1 || front > rear) {
        printf("\nThe queue is currently empty.\n");
    } else {
        printf("\nQueue elements (front to rear):\n");
        for (int i = front; i <= rear; i++) {
            printf("%d  ", queue[i]);
        }
        printf("\n");
    }
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Queue Operations Menu ---\n");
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

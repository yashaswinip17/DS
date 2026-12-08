#include <stdio.h>
#include <stdlib.h>

#define MAX 5 // Maximum size of the stack

int stack[MAX];
int top = -1; // -1 indicates the stack is initially empty

// Function to add an element to the stack
void push(int value) {
    if (top == MAX - 1) {
        printf("\n[Error] Stack Overflow! Cannot push %d, the stack is full.\n", value);
    } else {
        top++;
        stack[top] = value;
        printf("\nPushed %d onto the stack.\n", value);
    }
}

// Function to remove the top element from the stack
void pop() {
    if (top == -1) {
        printf("\n[Error] Stack Underflow! Cannot pop, the stack is empty.\n");
    } else {
        printf("\nPopped %d from the stack.\n", stack[top]);
        top--;
    }
}

// Function to display all elements in the stack
void display() {
    if (top == -1) {
        printf("\nThe stack is currently empty.\n");
    } else {
        printf("\nStack elements (top to bottom):\n");
        for (int i = top; i >= 0; i--) {
            printf("| %d |\n", stack[i]);
        }
        printf("-----\n");
    }
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Stack Operations Menu ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the value to push: ");
                scanf("%d", &value);
                push(value);
                break;
            case 2:
                pop();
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

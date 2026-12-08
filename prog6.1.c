#include <stdio.h>
#include <stdlib.h>

// Define the structure of a node
struct Node {
    int data;
    struct Node* next;
};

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

// Create a linked list with 'n' nodes and return its head
struct Node* createList(int n) {
    struct Node *head = NULL, *temp = NULL, *newNode = NULL;
    int value;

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
    return head;
}

// Display the contents of a linked list
void display(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// 1. Sort the linked list in ascending order (Bubble Sort by swapping data)
void sortList(struct Node* head) {
    if (head == NULL || head->next == NULL) {
        printf("\nList has 0 or 1 element; already sorted.\n");
        return;
    }

    struct Node *i, *j;
    int temp;

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data > j->data) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
    printf("\nLinked list sorted in ascending order.\n");
}

// 2. Reverse the linked list (Iterative 3-pointer method)
struct Node* reverseList(struct Node* head) {
    if (head == NULL) {
        printf("\nList is empty; nothing to reverse.\n");
        return NULL;
    }

    struct Node *prev = NULL, *current = head, *nextNode = NULL;

    while (current != NULL) {
        nextNode = current->next; // Store next node
        current->next = prev;     // Reverse current node's pointer
        prev = current;           // Move prev one step forward
        current = nextNode;       // Move current one step forward
    }

    printf("\nLinked list reversed successfully.\n");
    return prev; // New head of the reversed list
}

// 3. Concatenate List 2 at the end of List 1
struct Node* concatenateLists(struct Node* head1, struct Node* head2) {
    if (head1 == NULL) {
        printf("\nList 1 was empty; concatenated list is List 2.\n");
        return head2;
    }
    if (head2 == NULL) {
        printf("\nList 2 was empty; concatenated list remains List 1.\n");
        return head1;
    }

    struct Node* temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;

    printf("\nLists concatenated successfully.\n");
    return head1;
}

int main() {
    struct Node *list1 = NULL, *list2 = NULL;
    int choice, n;

    while (1) {
        printf("\n--- Singly Linked List Operations Menu ---\n");
        printf("1. Create List 1\n");
        printf("2. Create List 2\n");
        printf("3. Display List 1 & List 2\n");
        printf("4. Sort List 1\n");
        printf("5. Reverse List 1\n");
        printf("6. Concatenate List 2 into List 1\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes for List 1: ");
                scanf("%d", &n);
                list1 = (n > 0) ? createList(n) : NULL;
                break;
            case 2:
                printf("Enter number of nodes for List 2: ");
                scanf("%d", &n);
                list2 = (n > 0) ? createList(n) : NULL;
                break;
            case 3:
                printf("\nList 1: ");
                display(list1);
                printf("List 2: ");
                display(list2);
                break;
            case 4:
                sortList(list1);
                printf("Sorted List 1: ");
                display(list1);
                break;
            case 5:
                list1 = reverseList(list1);
                printf("Reversed List 1: ");
                display(list1);
                break;
            case 6:
                list1 = concatenateLists(list1, list2);
                list2 = NULL; // Avoid dangling duplicate reference
                printf("Concatenated List 1: ");
                display(list1);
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

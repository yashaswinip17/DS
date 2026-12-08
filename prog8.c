#include <stdio.h>
#include <stdlib.h>

// Define the structure of a BST node
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Helper function to allocate memory and create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("\n[Error] Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// a. Insert a node into the Binary Search Tree
struct Node* insert(struct Node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else {
        printf("\n[Notice] Duplicate value %d ignored (BST stores unique keys).\n", value);
    }

    return root;
}

// b(i). In-order Traversal (Left -> Root -> Right)
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d  ", root->data);
        inorder(root->right);
    }
}

// b(ii). Pre-order Traversal (Root -> Left -> Right)
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d  ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// b(iii). Post-order Traversal (Left -> Right -> Root)
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d  ", root->data);
    }
}

// c. Display the tree structure (90-degree rotated visual hierarchy)
void displayTree(struct Node* root, int space) {
    if (root == NULL) {
        return;
    }

    space += 5; // Increase distance between levels

    // Process right child first (appears on top)
    displayTree(root->right, space);

    // Print current node after spacing
    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);

    // Process left child (appears on bottom)
    displayTree(root->left, space);
}

int main() {
    struct Node* root = NULL;
    int choice, n, value;

    while (1) {
        printf("\n--- Binary Search Tree (BST) Menu ---\n");
        printf("1. Construct / Insert into BST\n");
        printf("2. In-order Traversal\n");
        printf("3. Pre-order Traversal\n");
        printf("4. Post-order Traversal\n");
        printf("5. Display Tree Elements\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the number of elements to insert: ");
                scanf("%d", &n);
                for (int i = 1; i <= n; i++) {
                    printf("Enter element %d: ", i);
                    scanf("%d", &value);
                    root = insert(root, value);
                }
                printf("\nBST updated successfully.\n");
                break;
            case 2:
                if (root == NULL) {
                    printf("\nThe tree is empty.\n");
                } else {
                    printf("\nIn-order Traversal (Sorted): ");
                    inorder(root);
                    printf("\n");
                }
                break;
            case 3:
                if (root == NULL) {
                    printf("\nThe tree is empty.\n");
                } else {
                    printf("\nPre-order Traversal: ");
                    preorder(root);
                    printf("\n");
                }
                break;
            case 4:
                if (root == NULL) {
                    printf("\nThe tree is empty.\n");
                } else {
                    printf("\nPost-order Traversal: ");
                    postorder(root);
                    printf("\n");
                }
                break;
            case 5:
                if (root == NULL) {
                    printf("\nThe tree is empty.\n");
                } else {
                    printf("\nTree Structure (Rotated 90 degrees counter-clockwise):\n");
                    displayTree(root, 0);
                    printf("\nElements in Ascending Order: ");
                    inorder(root);
                    printf("\n");
                }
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

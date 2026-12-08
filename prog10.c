#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100 // Maximum allowed hash table size (2-digit addresses: 00 to 99)

// Structure to represent an Employee Record
struct Employee {
    int key;        // 4-digit unique employee key
    char name[50];  // Employee name
    int isOccupied; // Flag: 0 = Empty, 1 = Occupied
};

struct Employee hashTable[MAX_SIZE];
int m; // Size of the hash table

// Initialize all memory locations in the hash table as empty
void initializeTable() {
    for (int i = 0; i < m; i++) {
        hashTable[i].key = -1;
        hashTable[i].isOccupied = 0;
    }
}

// Hash Function: H(K) = K mod m
int hashFunction(int key) {
    return key % m;
}

// Insert an employee record using Linear Probing
void insertRecord(int key, char name[]) {
    int homeAddress = hashFunction(key);
    int index = homeAddress;
    int i = 0;

    // Probe linearly if a collision occurs
    while (hashTable[index].isOccupied == 1) {
        // Check for duplicate key
        if (hashTable[index].key == key) {
            printf("\n[Error] Duplicate key %04d! Record already exists at address %02d.\n", key, index);
            return;
        }

        i++;
        if (i == m) {
            printf("\n[Error] Hash Table Overflow! Cannot insert key %04d.\n", key);
            return;
        }

        // Linear probing step: (H(K) + i) mod m
        index = (homeAddress + i) % m;
    }

    // Store the record at the resolved address
    hashTable[index].key = key;
    snprintf(hashTable[index].name, sizeof(hashTable[index].name), "%s", name);
    hashTable[index].isOccupied = 1;

    if (i == 0) {
        printf("Inserted Key %04d (%s) at Home Address %02d.\n", key, name, index);
    } else {
        printf("Collision at %02d! Resolved via Linear Probing -> Inserted Key %04d (%s) at Address %02d.\n",
               homeAddress, key, name, index);
    }
}

// Search for an employee record by 4-digit key
void searchRecord(int key) {
    int homeAddress = hashFunction(key);
    int index = homeAddress;
    int i = 0;

    while (hashTable[index].isOccupied == 1 && i < m) {
        if (hashTable[index].key == key) {
            printf("\n[Found] Key: %04d | Name: %s | Memory Address: %02d\n",
                   hashTable[index].key, hashTable[index].name, index);
            return;
        }
        i++;
        index = (homeAddress + i) % m;
    }

    printf("\n[Not Found] Employee record with key %04d does not exist.\n", key);
}

// Display the entire Hash Table (2-digit address space L)
void displayTable() {
    printf("\n--- Hash Table Contents (Address Space L) ---\n");
    printf("Address (L) | Key (K) | Employee Name\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < m; i++) {
        if (hashTable[i].isOccupied == 1) {
            printf("    %02d      |  %04d   | %s\n", i, hashTable[i].key, hashTable[i].name);
        } else {
            printf("    %02d      |  ----   | [Empty]\n", i);
        }
    }
    printf("-----------------------------------------\n");
}

int main() {
    int n, key, choice;
    char name[50];

    printf("Enter the size of the Hash Table m (10 to 100 for 2-digit addresses): ");
    scanf("%d", &m);

    if (m <= 0 || m > MAX_SIZE) {
        printf("Invalid hash table size! Please enter a value between 1 and %d.\n", MAX_SIZE);
        return 1;
    }

    initializeTable();

    printf("Enter the number of employee records (N): ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        printf("\nRecord %d:\n", i);
        printf("Enter 4-digit Employee Key (1000-9999): ");
        scanf("%d", &key);
        printf("Enter Employee Name: ");
        scanf(" %[^\n]", name);

        insertRecord(key, name);
    }

    displayTable();

    // Optional interactive menu for searching or inserting more records
    while (1) {
        printf("\n--- Hash Table Operations ---\n");
        printf("1. Search Employee Record\n");
        printf("2. Insert New Record\n");
        printf("3. Display Hash Table\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter 4-digit key to search: ");
                scanf("%d", &key);
                searchRecord(key);
                break;
            case 2:
                printf("Enter 4-digit Employee Key: ");
                scanf("%d", &key);
                printf("Enter Employee Name: ");
                scanf(" %[^\n]", name);
                insertRecord(key, name);
                break;
            case 3:
                displayTable();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

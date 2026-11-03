#include <stdio.h>
#include <stdlib.h>

// Define the structure of a Node
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 1. Insertion at the beginning (First)
struct Node* insertAtFirst(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = head;
    return newNode; // New node becomes the new head
}

// 2. Insertion at the end (Last)
struct Node* insertAtLast(struct Node* head, int data) {
    struct Node* newNode = createNode(data);

    // If the list is empty, make the new node the head
    if (head == NULL) {
        return newNode;
    }

    struct Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

// 3. Insertion at a specific position (1-indexed)
struct Node* insertAtPosition(struct Node* head, int data, int position) {
    if (position < 1) {
        printf("Invalid position! Position should be >= 1.\n");
        return head;
    }

    // If inserting at position 1, reuse insertAtFirst
    if (position == 1) {
        return insertAtFirst(head, data);
    }

    struct Node* newNode = createNode(data);
    struct Node* temp = head;

    // Traverse to the node just before the insertion position (position - 1)
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    // If the position is out of bounds (greater than list length + 1)
    if (temp == NULL) {
        printf("Position out of bounds!\n");
        free(newNode); // Free allocated memory to avoid leaks
        return head;
    }

    // Link the new node into the list
    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

// Function to print the linked list
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return;
    }
    struct Node* temp = head;
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;
    int choice, data, position;

    while (1) {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Insert at First\n");
        printf("2. Insert at Last\n");
        printf("3. Insert at Specific Position\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data to insert at first: ");
                scanf("%d", &data);
                head = insertAtFirst(head, data);
                displayList(head);
                break;
            case 2:
                printf("Enter data to insert at last: ");
                scanf("%d", &data);
                head = insertAtLast(head, data);
                displayList(head);
                break;
            case 3:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &position);
                head = insertAtPosition(head, data, position);
                displayList(head);
                break;
            case 4:
                displayList(head);
                break;
            case 5:
                printf("Exiting program...\n");
                // Free memory before exiting
                while (head != NULL) {
                    struct Node* temp = head;
                    head = head->next;
                    free(temp);
                }
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

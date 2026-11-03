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

// Function to insert at the end (for setup/testing)
struct Node* insertAtLast(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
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

// 1. Deletion from the beginning (First)
struct Node* deleteFromFirst(struct Node* head) {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return NULL;
    }
    struct Node* temp = head;
    head = head->next; // Move head to the next node
    printf("Deleted element: %d\n", temp->data);
    free(temp); // Free memory of old head
    return head;
}

// 2. Deletion from the end (Last)
struct Node* deleteFromLast(struct Node* head) {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return NULL;
    }

    // If there is only one node in the list
    if (head->next == NULL) {
        printf("Deleted element: %d\n", head->data);
        free(head);
        return NULL;
    }

    struct Node* temp = head;
    // Traverse to the second-to-last node
    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    struct Node* lastNode = temp->next;
    printf("Deleted element: %d\n", lastNode->data);
    temp->next = NULL; // Unlink the last node
    free(lastNode);
    return head;
}

// 3. Deletion from a specific position (1-indexed)
struct Node* deleteFromPosition(struct Node* head, int position) {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return NULL;
    }

    if (position < 1) {
        printf("Invalid position! Position should be >= 1.\n");
        return head;
    }

    // If deleting the first node
    if (position == 1) {
        return deleteFromFirst(head);
    }

    struct Node* temp = head;
    // Traverse to the node just before the target position (position - 1)
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    // If position is out of bounds
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of bounds!\n");
        return head;
    }

    struct Node* nodeToDelete = temp->next;
    temp->next = nodeToDelete->next; // Bypass the node to be deleted
    printf("Deleted element: %d\n", nodeToDelete->data);
    free(nodeToDelete);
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

    // Insert some initial data for testing deletions
    head = insertAtLast(head, 10);
    head = insertAtLast(head, 20);
    head = insertAtLast(head, 30);
    head = insertAtLast(head, 40);

    while (1) {
        printf("\n--- Singly Linked List Deletion Operations ---\n");
        printf("1. Delete from First\n");
        printf("2. Delete from Last\n");
        printf("3. Delete from Specific Position\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                head = deleteFromFirst(head);
                displayList(head);
                break;
            case 2:
                head = deleteFromLast(head);
                displayList(head);
                break;
            case 3:
                printf("Enter position to delete: ");
                scanf("%d", &position);
                head = deleteFromPosition(head, position);
                displayList(head);
                break;
            case 4:
                displayList(head);
                break;
            case 5:
                printf("Exiting program...\n");
                // Free remaining memory before exiting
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

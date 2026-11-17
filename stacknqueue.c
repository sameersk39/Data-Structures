#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* newNode(int data) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data = data;
    temp->next = NULL;
    return temp;
}

void printList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}


struct Node* push(struct Node* top, int data) {
    struct Node* temp = newNode(data);
    temp->next = top;
    return temp;
}

struct Node* pop(struct Node* top) {
    if (top == NULL) {
        printf("Stack Underflow!\n");
        return NULL;
    }
    struct Node* temp = top;
    printf("Popped: %d\n", top->data);
    top = top->next;
    free(temp);
    return top;
}


struct Node *front = NULL, *rear = NULL;

void enqueue(int data) {
    struct Node* temp = newNode(data);
    if (rear == NULL) {
        front = rear = temp;
        return;
    }
    rear->next = temp;
    rear = temp;
}

void dequeue() {
    if (front == NULL) {
        printf("Queue Underflow!\n");
        return;
    }
    struct Node* temp = front;
    printf("Dequeued: %d\n", front->data);
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    free(temp);
}


int main() {

    printf("--- STACK (LIFO) ---\n");
    struct Node* stackTop = NULL;
    stackTop = push(stackTop, 10);
    stackTop = push(stackTop, 20);
    stackTop = push(stackTop, 30);

    printf("Stack: ");
    printList(stackTop);

    stackTop = pop(stackTop);
    printf("After Pop: ");
    printList(stackTop);


    printf("\n--- QUEUE (FIFO) ---\n");
    enqueue(100);
    enqueue(200);
    enqueue(300);

    printf("Queue: ");
    printList(front);

    dequeue();
    printf("After Dequeue: ");
    printList(front);

    return 0;
}

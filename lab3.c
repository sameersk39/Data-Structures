#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int queue[MAX];
int front = -1;
int rear = -1;

void insert(int value);
void delete();
void display();

int main(){
    int choice, value;
    while(1){
        printf("Menu Operation:");
        printf("1. Insert \n2. Delete \n3.Display \n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;
            case 2:
                delete();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }

}
}
void insert(int value) {
    if (rear==MAX-1){
        printf("Queue Overflow!!!!");
        return;
    }

    else if(front==-1)
        front=0;
    rear++;
    queue[rear]=value;
}

void delete() {

    if(front==-1){
        printf("Queue is Underflow");
    }
    else{
        printf("Deleted item is: %d",queue[front]);
        front=front+1;}
}


void display() {
    if (front==-1 || front>rear){
        printf("Queue is empty.\n");
        return;
    }
    else{
    printf("Queue elements are: ");
    for (int i = front; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");}
}




























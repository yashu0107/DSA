#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

// Initialize the queue
void initializeQueue(Queue* q) {
    q->front = q->rear = NULL;
}

// Enqueue operation to add an element to the rear
void enqueue(Queue* q, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    printf("%d enqueued to queue\n", value);
}

// Dequeue operation to remove an element from the front
int dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node* temp = q->front;
    int value = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    printf("%d dequeued from queue\n", value);
    return value;
}

// Peek the front element without removing
int peek(Queue* q) {
    if (q->front != NULL) {
        return q->front->data;
    }
    printf("Queue is empty\n");
    return -1;
}

int main() {
    Queue q;
    initializeQueue(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);

    printf("Front element is %d\n", peek(&q));

    dequeue(&q);
    dequeue(&q);
    dequeue(&q);

    dequeue(&q);  // Attempt to dequeue from empty queue

    return 0;
}

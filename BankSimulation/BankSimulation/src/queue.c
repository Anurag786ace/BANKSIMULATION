#include <stdio.h>
#include <stdlib.h>
#include "bank.h"

void enqueueCustomer(struct Queue *q, struct Customer c) {
    struct CustomerNode *newNode = (struct CustomerNode*)malloc(sizeof(struct CustomerNode));
    newNode->customer = c;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

struct Customer dequeueCustomer(struct Queue *q) {
    struct Customer emptyCustomer = {-1, 0.0};
    if (q->front == NULL) return emptyCustomer;

    struct CustomerNode *temp = q->front;
    struct Customer c = temp->customer;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return c;
}

int queueLength(struct Queue *q) {
    int length = 0;
    struct CustomerNode *temp = q->front;
    while (temp != NULL) {
        length++;
        temp = temp->next;
    }
    return length;
}
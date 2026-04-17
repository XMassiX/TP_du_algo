#include <stdio.h>
#include <stdlib.h>
#include "list_de_massi.h"

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void addNodeAtBeginning(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
}

void addNode(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void addNodeAfter(struct Node* prevNode, int data) {
    if (prevNode == NULL) {
        printf("Error: Previous node cannot be NULL!\n");
        return;
    }
    
    struct Node* newNode = createNode(data);
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

void displayList(struct Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    struct Node* temp = head;
    while (temp != NULL) {
        if (temp->next == NULL) {
            printf("[%d |NULL]", temp->data);
        } else {
            printf("[%d |.]->", temp->data);
        }
        temp = temp->next;
    }
    printf("\n");
}

int search(struct Node* head, int key) {
    struct Node* temp = head;
    
    if (temp == NULL) {
        printf("List is empty!\n");
        return 0;
    }
    
    while (temp != NULL) {
        if (temp->data == key) {
            return 1;  // found
        }
        temp = temp->next;
    }
    return 0;  // not found
}

void freeList(struct Node** head) {
    struct Node* temp;
    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

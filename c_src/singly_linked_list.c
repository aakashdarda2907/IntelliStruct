#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "singly_linked_list.h"

// Create an empty list
SinglyLinkedList* create_list() {
    SinglyLinkedList* list = (SinglyLinkedList*)malloc(sizeof(SinglyLinkedList));
    if (list == NULL) {
        fprintf(stderr, "Memory allocation failed for list.\n");
        return NULL;
    }
    list->head = NULL;
    list->size = 0;
    return list;
}

// Insert at front
void insert_front(SinglyLinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed for node.\n");
        return;
    }
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

// Insert at back
void insert_back(SinglyLinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed for node.\n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    list->size++;
}

// Delete first occurrence of value
void delete_value(SinglyLinkedList* list, int value) {
    if (list->head == NULL) return;

    Node* temp = list->head;
    Node* prev = NULL;

    while (temp != NULL && temp->data != value) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return; // value not found

    if (prev == NULL) {
        list->head = temp->next; // deleting head
    } else {
        prev->next = temp->next;
    }

    free(temp);
    list->size--;
}

// Search for value
int search(SinglyLinkedList* list, int value) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data == value) return 1;
        temp = temp->next;
    }
    return 0;
}

// Print list elements
void print_list(SinglyLinkedList* list) {
    Node* temp = list->head;
    printf("List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Convert list to JSON
char* list_to_json(SinglyLinkedList* list) {
    char* buffer = (char*)malloc(1024 * sizeof(char));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate JSON buffer.\n");
        return NULL;
    }

    sprintf(buffer, "{\"type\":\"singly_linked_list\",\"size\":%d,\"elements\":[", list->size);

    Node* temp = list->head;
    char temp_buffer[20];
    while (temp != NULL) {
        sprintf(temp_buffer, "%d", temp->data);
        strcat(buffer, temp_buffer);
        if (temp->next != NULL) strcat(buffer, ",");
        temp = temp->next;
    }

    strcat(buffer, "]}");
    return buffer;
}

// Free list memory
void free_list(SinglyLinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
    free(list);
}
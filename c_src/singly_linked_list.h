#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <stddef.h> // For NULL

// Node structure for Singly Linked List
typedef struct Node {
    int data;            // Value stored in the node
    struct Node* next;   // Pointer to the next node
} Node;

// Singly Linked List structure
typedef struct {
    Node* head;   // Pointer to the first node
    int size;     // Number of elements in the list
} SinglyLinkedList;


// Creates and initializes an empty list
SinglyLinkedList* create_list();

// Inserts a new node at the beginning
void insert_front(SinglyLinkedList* list, int value);

// Inserts a new node at the end
void insert_back(SinglyLinkedList* list, int value);

// Deletes the first occurrence of a value
void delete_value(SinglyLinkedList* list, int value);

// Searches for a value, returns 1 if found, else 0
int search(SinglyLinkedList* list, int value);

// Prints the list elements
void print_list(SinglyLinkedList* list);

// Converts the list into a JSON string representation
char* list_to_json(SinglyLinkedList* list);

// Frees all nodes and destroys the list
void free_list(SinglyLinkedList* list);

#endif // SINGLY_LINKED_LIST_H
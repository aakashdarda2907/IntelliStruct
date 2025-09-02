#include <stdio.h>
#include <stdlib.h> // Required for malloc and free
#include <string.h> // Required for string manipulation functions like sprintf and strcat

#include "stack.h" // Include our custom header file

// Creates and initializes a new stack.
Stack* create_stack() {
    // Allocate memory on the heap for a Stack struct.
    // 'sizeof(Stack)' ensures we allocate the correct amount of memory.
    Stack* s = (Stack*)malloc(sizeof(Stack));
    if (s == NULL) {
        // Error handling: if malloc fails, it returns NULL.
        fprintf(stderr, "Failed to allocate memory for stack.\n");
        return NULL;
    }
    // Initialize the top of the stack to -1, indicating it's empty.
    s->top = -1;
    return s;
}

// Checks if the stack is full.
int is_stack_full(Stack* s) {
    // The stack is full if 'top' has reached the last index of the array.
    return s->top == MAX_STACK_SIZE - 1;
}

// Checks if the stack is empty.
int is_stack_empty(Stack* s) {
    // The stack is empty if 'top' is -1.
    return s->top == -1;
}

// Pushes an item onto the stack.
void push(Stack* s, int item) {
    if (is_stack_full(s)) {
        printf("Stack Overflow: Cannot push item, stack is full.\n");
        return;
    }
    // Increment 'top' first, then place the new item at the new 'top' index.
    s->items[++(s->top)] = item;
}

// Pops an item from the stack.
int pop(Stack* s) {
    if (is_stack_empty(s)) {
        printf("Stack Underflow: Cannot pop item, stack is empty.\n");
        return -1; // Return an error value
    }
    // Return the item at the current 'top' index, then decrement 'top'.
    return s->items[(s->top)--];
}

// Peeks at the top item of the stack.
int peek(Stack* s) {
    if (is_stack_empty(s)) {
        printf("Cannot peek, stack is empty.\n");
        return -1; // Return an error value
    }
    // Return the item at the current 'top' index without changing 'top'.
    return s->items[s->top];
}

// Generates a JSON string representation of the stack's state.
char* stack_to_json(Stack* s) {
    // Allocate a buffer to build the JSON string.
    // We allocate a generous size. A more robust solution might calculate the exact size.
    // 1024 bytes is enough for our purposes.
    // IMPORTANT: We use malloc so the string exists on the heap and persists after
    // this function returns. The code that calls this function (in our Wasm bridge)
    // will be responsible for calling free() on this memory later.
    char* buffer = (char*)malloc(1024 * sizeof(char));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for JSON buffer.\n");
        return NULL;
    }

    // Start building the JSON string.
    // snprintf is a safe way to write to a buffer, preventing overflows.
    char temp_buffer[20]; // for individual numbers
    sprintf(buffer, "{\"type\":\"stack\", \"max_size\":%d, \"top\":%d, \"elements\":[", MAX_STACK_SIZE, s->top);

    // Loop through the elements in the stack and add them to the JSON array.
    for (int i = 0; i <= s->top; i++) {
        sprintf(temp_buffer, "%d", s->items[i]);
        strcat(buffer, temp_buffer);
        // Add a comma after each element except the last one.
        if (i < s->top) {
            strcat(buffer, ",");
        }
    }

    // Close the JSON array and object.
    strcat(buffer, "]}");

    return buffer;
}

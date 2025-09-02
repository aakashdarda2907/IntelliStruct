#ifndef STACK_H
#define STACK_H

// Define a maximum size for the stack. This keeps our array-based implementation simple.
#define MAX_STACK_SIZE 50

// The structure definition for our Stack.
// It contains an array to hold the integer items and an integer 'top'
// which acts as an index to the top-most element.
typedef struct {
    int items[MAX_STACK_SIZE];
    int top;
} Stack;

// --- Function Prototypes ---
// These declare the functions that can be used to manipulate a Stack.
// The actual logic is in the corresponding .c file.

// Creates and initializes a new stack in memory.
// Returns a pointer to the created Stack.
Stack* create_stack();

// Checks if the stack is full.
// Returns 1 if full, 0 otherwise.
int is_stack_full(Stack* s);

// Checks if the stack is empty.
// Returns 1 if empty, 0 otherwise.
int is_stack_empty(Stack* s);

// Pushes an integer item onto the top of the stack.
void push(Stack* s, int item);

// Pops (removes and returns) the item from the top of thestack.
// Returns the popped item. Returns -1 or an error code if the stack is empty.
int pop(Stack* s);

// Peeks at the top item of the stack without removing it.
// Returns the top item. Returns -1 or an error code if the stack is empty.
int peek(Stack* s);

// Generates a JSON string representation of the stack.
// This is crucial for sending the stack's state to the frontend.
// The caller is responsible for freeing the memory allocated for the returned string.
char* stack_to_json(Stack* s);

#endif // STACK_H

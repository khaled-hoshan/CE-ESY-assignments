#include <stdio.h> //standard Input/Output.
#include <string.h> //includes functions to manipulate text strings.

// -------------------------------------------------------
// #define creates a macro before compiling,
// the word SIZE will be replaced with the value next to it every time it appears.
// -------------------------------------------------------
#define SIZE 50 // this value can be changed to test overflow vs normal case

// -------------------------------------------------------
// typedef struct creates a custom data type grouping related variables together.
// -------------------------------------------------------
typedef struct {
    char buffer[SIZE]; //the actual array storing characters.
    int head; //READ from next.
    int tail; //where we WRITE to next.
    int count; //number of items that are currently in the buffer.
} CircularBuffer;

// -------------------------------------------------------
// initialize the buffer to an empty state
// -------------------------------------------------------
void init(CircularBuffer *cb) {
    cb->head  = 0;
    cb->tail  = 0;
    cb->count = 0;
}

// -------------------------------------------------------
// a function that checks if the buffer has reached its maximum capacity.
// -------------------------------------------------------
int isFull(CircularBuffer *cb) {
    return cb->count == SIZE;
}

// -------------------------------------------------------
// a function that checks if the buffer is completely empty.
// -------------------------------------------------------
int isEmpty(CircularBuffer *cb) {
    return cb->count == 0;
}

// -------------------------------------------------------
// write a character to the buffer logic:
//   1. check if buffer is full to print overflow warning by calling isFull function.
//   2. assign data at buffer tail
//   3. moving tail forward by 1, then after it reaches SIZE it wraps back to 0 using % SIZE.
//   4. increment count after successfully adding an item.
// -------------------------------------------------------
void write(CircularBuffer *cb, char data) {
    if (isFull(cb)) {
        printf("[Overflow!] Buffer full, could not write '%c'\n", data);
        return;
    }
    cb->buffer[cb->tail] = data;
    cb->tail = (cb->tail + 1) % SIZE;  // wrap around!
    cb->count++;
}

// -------------------------------------------------------
// Read and remove a character from the buffer logic:
//   1. check if buffer is empty to print underflow warning using isEmpty function.
//   2. get data from buffer head.
//   3. move head forward by 1, then same wrap-around trick as write.
//   4. decrement count after removing an item.
//   5. return the character
// -------------------------------------------------------
char read(CircularBuffer *cb) {
    if (isEmpty(cb)) {
        printf("[Underflow!] Buffer is empty!\n");
        return '\0';  // null character = nothing to return
    }
    char data = cb->buffer[cb->head];
    cb->head = (cb->head + 1) % SIZE;  // wrap around!
    cb->count--;
    return data;
}

// -------------------------------------------------------
// main
// -------------------------------------------------------
int main() {
    CircularBuffer cb;
    init(&cb); 

    char name[100];
    printf("Enter your name: ");
    scanf("%s", name);  

    // Append "CE-ESY" to the name
    strcat(name, "CE-ESY");
    printf("Full string to store: %s\n", name);
    printf("Buffer size: %d | String length: %lu\n\n", SIZE, strlen(name));

    // Write data to the circular buffer
    printf("--- Writing to buffer ---\n");
    for (int i = 0; i < strlen(name); i++) {
        write(&cb, name[i]);
    }

    // Read back from the buffer and print
    printf("\n--- Reading from buffer ---\n");
    printf("Output: ");
    while (!isEmpty(&cb)) {
        printf("%c", read(&cb));
    }
    printf("\n");

    // Confirm buffer is empty
    if (isEmpty(&cb)) {
        printf("\nBuffer is now empty. ✓\n");
    }

    return 0;
}
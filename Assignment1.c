#include <stdio.h>
#include <stdbool.h>
#include <string.h> // Required for strcat and strlen

// STEP 1: Change this number manually for your two tests
// Test 1: Set to 30 (less than name length)
// Test 2: Set to 40 (more than name length)
#define BUFFER_SIZE 30

typedef struct
{
    char buffer[BUFFER_SIZE];
    int head;  // Index for next write
    int tail;  // Index for next read
    int count; // Number of items currently in buffer
} CircularBuffer;

// Initialize the buffer
void init(CircularBuffer *cb)
{
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

// Check if buffer is full
bool isFull(CircularBuffer *cb)
{
    return cb->count == BUFFER_SIZE;
}

// Check if buffer is empty
bool isEmpty(CircularBuffer *cb)
{
    return cb->count == 0;
}

// Add an item to the buffer
bool push(CircularBuffer *cb, char data)
{
    if (isFull(cb))
    {
        printf("Buffer full! Cannot push %c\n", data);
        return false;
    }
    cb->buffer[cb->head] = data;
    cb->head = (cb->head + 1) % BUFFER_SIZE; // Wrap around
    cb->count++;
    return true;
}

// Remove and return an item from the buffer
bool pop(CircularBuffer *cb, char *data)
{
    if (isEmpty(cb))
    {
        printf("Buffer empty! Cannot pop.\n");
        return false;
    }
    *data = cb->buffer[cb->tail];
    cb->tail = (cb->tail + 1) % BUFFER_SIZE; // Wrap around
    cb->count--;
    return true;
}

int main()
{
    CircularBuffer cb;
    init(&cb);

    char name[128];

    printf("Current Buffer Size: %d\n", BUFFER_SIZE);

    // 1. Get user name
    printf("Enter your name: ");
    if (scanf("%s", name) != 1)
        return 1;

    // 2. Append "CE-ESY"
    strcat(name, "CE-ESY");

    // 3. Write each character to the buffer
    for (int i = 0; i < strlen(name); i++)
    {
        push(&cb, name[i]);
    }

    // 4. Read back and print until empty
    printf("Output from buffer: ");
    char val;
    while (!isEmpty(&cb))
    {
        if (pop(&cb, &val))
        {
            printf("%c", val);
        }
    }
    printf("\n");

    // 5. Final check to ensure buffer is empty
    if (isEmpty(&cb))
    {
        printf("Verification: Buffer is empty.\n");
    }

    return 0;
}
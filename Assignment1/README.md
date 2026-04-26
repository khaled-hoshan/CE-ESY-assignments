**hope this readme file finds you safe**

# Assignment 1 - Circular Buffer in C

## What is a Circular Buffer?
A circular buffer is a fixed-size data structure that works like a loop.
When the write pointer reaches the end of the array, it wraps back to the beginning.
This makes it memory-efficient and commonly used in embedded systems and networking.

## How this solution works
- `init()` : resets the buffer
- `write()` : adds a character at the tail pointer, wraps around using % SIZE
- `read()` : removes a character from the head pointer, wraps around using % SIZE
- Overflow is handled by checking if the buffer is full before writing
- Underflow is handled by checking if the buffer is empty before reading

## How to run
1. Prerequisites:
    You will need a C compiler (like gcc) installed on your system.

    Linux/macOS: Standard gcc or clang.

    Windows: MinGW or WSL.
    
2. Compilation: gcc prog.c -o assignment1
   
3. Execution:
   Run the executable:

    Linux/macOS: ./assignment1

    Windows: .\assignment1.exe
    
4. Enter your name when prompted

## Test cases
- Set SIZE to a small number (e.g. 5) to trigger overflow
- Set SIZE to a large number (e.g. 50) to test normal operation

## Development Environment
- **Compiler**: GCC (GNU Compiler Collection)
- **Language**: C11 Standard
- **Operating System**: Arch Linux (I use Arch, by the way ^ _ ^).


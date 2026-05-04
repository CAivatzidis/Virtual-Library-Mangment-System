Virtual Library Management System
Author: Aivatzidis Christos

A comprehensive Library Management System implemented in C

The system supports advanced data structures and algorithms including:
- **Linked Lists** for books and members
- **AVL Trees** for fast book search by title
- **Max-Heap** for book recommendations
- Dynamic memory management and proper cleanup

## Features
- Add genres, books, and members
- Loan and return books (with "lost" or "ok" status)
- Rate books (0-10)
- Search books by title (AVL Tree)
- View top recommended books (Heap)
- Display books per genre after distribution of slots
- View active members
- Full memory deallocation (`X` command)
- Input processing from file

  
 ## Technologies & Data Structures

- **Language:** C
- **Data Structures:**
  - Singly Linked Lists
  - AVL Trees (with rotations)
  - Binary Heap (Max Heap for recommendations)
- **File I/O**
- **Dynamic Memory Allocation**

## How to Compile & Run
gcc -Wall -Wextra -std=c11 main.c -o library.exe -lm
./library.exe Final_Test_CAP64.txt

Ceck Final_Test_64CAP_results.txt to see the excpected results


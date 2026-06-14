Arbitrary Precision Calculator

Overview

The Arbitrary Precision Calculator is a C-based application designed to perform arithmetic operations on integers of virtually unlimited size. Unlike standard data types that are restricted by memory limits, this project uses linked lists to represent and manipulate large numbers efficiently.

Features

- Addition of large integers
- Subtraction of large integers
- Multiplication of large integers
- Division of large integers
- Handles numbers beyond the range of built-in data types
- Command-line based interface
- Efficient implementation using linked lists

Technologies Used

- Language: C
- Concepts: Linked Lists, Dynamic Memory Allocation, Pointers, File Organization, Data Structures, Arithmetic Algorithms

Project Structure

.
├── main.c
├── apc.h
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── helper_functions.c
└── README.md

How It Works

Large numbers are stored as linked lists, where each node contains a digit of the number. Arithmetic operations are performed digit by digit, similar to manual calculations, allowing the program to process numbers of arbitrary length.

Compilation

Use GCC to compile the project:

gcc *.c -o apc

Execution

./apc

Example

Enter Number 1 : 123456789123456789123456789
Enter Number 2 : 987654321987654321987654321

Choose Operation:
1. Addition
2. Subtraction
3. Multiplication
4. Division

Result:
1111111111111111111111111110

Challenges Faced

- Managing large numbers beyond standard integer limits.
- Implementing arithmetic operations using linked lists.
- Handling carry and borrow propagation efficiently.
- Debugging memory allocation and pointer-related issues.

Key Learnings

- Linked List implementation
- Dynamic Memory Management
- Arbitrary Precision Arithmetic
- Problem Solving and Debugging
- Modular Programming in C

Future Enhancements

- Support for negative numbers
- Floating-point arbitrary precision calculations
- Expression evaluation with multiple operators
- Performance optimization for very large inputs

Author

Yograj G S

Embedded Systems Trainee | C Programmer | Electronics & Communication Engineer

License

This project is developed for educational and learning purposes.

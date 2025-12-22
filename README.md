# Train Management System (C Mini Project)

**Train Management System** is a console-based application built as a C mini project to demonstrate structured programming and data structures in C. The system simulates core operations of train scheduling and ticket booking using a menu-driven terminal interface.

## Overview

The primary objective of this project was to apply different data structures to real-world logic. The project uses:

- **Array** → to store, search, and manage multiple train records  
- **Binary Tree** → to store booking information and allow structured insert/search traversal  

This reflects the use of both a **linear** and a **non-linear** data structure in a single system, as required by the project guidelines.

## Features

- Interactive menu-based terminal interface
- Add and view train details (array-based storage)
- Book tickets and manage passengers (binary tree storage)
- Modular C code using multiple `.c` and `.h` files
- Demonstrates DS concepts (insertion, traversal, lookup)
- Clear separation of logic and data representation

## Data Structures Used

### 1️⃣ Array for Train Records
- Train schedules are stored in arrays
- Allows sequential access and traversal
- Used for train lookup + display operations

### 2️⃣ Binary Tree for Booking System
- Each booking entry is inserted as a tree node
- Enables fast search and logically structured storage
- Supports future extension into AVL / BST-based lookup

## Project Structure

├── main.c
├── system.c / system.h
├── train.c / train.h
├── booking.c / booking.h
└── train_booking.exe (optional executable)

## How to Compile

1. Clone the project:
git clone https://github.com/Audatic07/C_mini_project.git
cd C_mini_project

Compile using GCC:
gcc main.c system.c train.c booking.c -o train_booking

Run:
./train_booking


Contributors:
aditya
aayush
akshansh

C++ Vending Machine Inventory & Point-of-Sale System

A console-based C++ application that simulates a digital vending machine and inventory
management system. Built using object-oriented programming (OOP), custom data structures,
sorting and searching algorithms, and persistent file storage.

Overview

This project manages a grocery vending machine inventory loaded from an external
data file (GroceryItems.txt). It combines a Binary Search Tree (BST) with dynamically
allocated object arrays to support fast multi-attribute lookups, real-time inventory CRUD
operations (Create, Read, Update, Delete), and customer purchasing workflows

Key Features

- Multi-Criteria Search Engine:
	- Search by ID: Uses a custom Binary Search Tree (BinaryTree)
	for fast tree-based item lookups.
	- Search by Name & Price: Sorts inventory dynamically
	using Insertion Sort (insertionSort, insertionSort_Price)
	and locates items using Binary Search (binarySearch_Name, binarySearch_Price).
- Full Inventory Management (CRUD):
	- View Inventory: Displays all available items in sorted tree order (showListOrder()).
	- Add & Edit Items: Updates item names, IDs, prices, and descriptions
	while enforcing input validation (preventing duplicate IDs, duplicate prices,
	and negative values) and synchronizing both the dynamic array and BST.
	- Remove Items: Deletes items from the Binary Search Tree and shifts array elements
	cleanly in memory.
- Persistent File I/O: Reads initial stock from GroceryItems.txt
on startup and automatically saves every addition, edit,
and deletion back to disk (saveToFile()).
- Customer Purchasing Mode: Interactive checkout flow (purchasingItems())
allowing users to select and buy items from live inventory.
- Object-Oriented Design & Inheritance: Demonstrates encapsulation and class inheritance
through the base VendingMachine class and derived Item child class.

Technologies & Concepts Used

- Language: C++ (<iostream>, <fstream>, <string>, <iomanip>, <cstdlib>)

- Data Structures & Algorithms: Binary Search Tree (BST), Dynamic Arrays (new/delete[]),
Insertion Sort, Binary Search

- Core Concepts: Object-Oriented Programming (Classes, Encapsulation, Inheritance),
File Handling, Dynamic Memory Management

- IDE & Version Control: Microsoft Visual Studio 2026, Git & GitHub

Project Structure

- main.cpp (StoreItems.cpp) - Main Menu Loop, User Input Handling, and Program Flow
- VendingMachine.h - Base Class Definition for Vending Machien Items
- Item.h - Deerived child class demonstrating inheritance
- BinaryTree.h - Binary Search Tree Implementation for ID-based operations
- Functions.h - Helper functions (sorting, searching, purchasing, file saving, etc..)
- GroceryItems.txt - Data file storing item names, IDs, prices, and descriptions

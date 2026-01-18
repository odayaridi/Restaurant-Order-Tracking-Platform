# Restaurant Order Tracking Platform

## Project Overview
A C++ restaurant order tracking platform that efficiently handles menu items and customer orders using custom-implemented data structures. The system provides a complete solution for restaurant staff to manage daily operations including menu management, order processing, and revenue tracking.

## Features
- **Menu Management**: Load, add, delete, display, and reset menu items
- **Order Processing**: Queue-based order management system
- **Order Tracking**: Track active orders (queue) and completed orders (stack)
- **Revenue Calculation**: Automatic calculation of total sales from completed orders
- **File Persistence**: Save and load menu items and completed orders
- **Interactive Interface**: User-friendly console-based menu system

## Data Structures

### Custom Implementations
- **DynamicArrayList**: Custom dynamic array for managing menu items
  - Dynamic resizing capability
  - Add, delete, and search operations
  - Memory-efficient storage

- **Queue (Linked List)**: Manages active customer orders
  - FIFO (First-In-First-Out) order processing
  - Enqueue new orders
  - Dequeue orders for processing

- **Stack (Linked List)**: Tracks completed orders
  - LIFO (Last-In-First-Out) for recent order access
  - Push completed orders
  - Pop for order history retrieval

## Requirements
- C++ compiler (C++11 or higher recommended)
- Standard Template Library (STL) for basic operations
- Text file support for data persistence

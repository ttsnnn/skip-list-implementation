# Skip List Implementation in C++

## Overview

This project implements a Skip List data structure in C++.

A Skip List is a probabilistic, multi-level linked list that allows efficient search, insertion, and deletion operations. Each node contains a key, a value, and pointers to nodes on different levels.

The implementation supports two node-level generation strategies and three maximum-level configuration modes.

## Technologies

- **Language:** C++
- **Core concepts:** Skip Lists, Linked Structures, Pointers, Dynamic Memory Allocation, Object-Oriented Programming
- **Libraries:** STL (`vector`), `<cmath>`, `<cstdlib>`, `<ctime>`

## Data Structure

Each node is represented by a `Node` structure containing:

- `key` — integer key used for searching and ordering;
- `value` — integer value stored in the node;
- `level` — highest level available to the node;
- `forward` — vector of pointers to subsequent nodes at each level.

The `SkipList` class manages the structure using:

- `header` — starting node of the list;
- `capacity` — number of stored elements;
- `current_level` — highest currently populated level;
- `MAX_LEVEL` — maximum permitted node level;
- `P` — probability used for random level generation.

## Implemented Operations

| Method | Description |
|---|---|
| `insert(key, value)` | Inserts a new key-value pair |
| `find(key)` | Searches for a node by key |
| `remove(key)` | Removes an element by key |
| `clone()` | Creates a copy of the Skip List |
| `clear()` | Removes all elements |
| `display()` | Displays the elements at each level |

If an inserted key already exists, the current implementation rejects the insertion.

## Configuration Options

### Node-Level Generation

Two strategies are available:

- **Random:** determines each node's level using probability `P`.
- **Deterministic:** assigns levels based on the insertion position, promoting every second node to a higher level according to the divisibility rule.

### Maximum-Level Configuration

Three modes are implemented:

- **Fixed (`LEVEL_FIXED`):** uses a predefined maximum level.
- **Unbounded (`LEVEL_UNBOUNDED`):** increases the maximum level as the number of elements grows.
- **Function of N (`FUNCTION_OF_N`):** calculates the maximum level using the logarithm of the current list size.

## Features

- Multi-level linked list structure.
- Configurable probability for random level generation.
- Deterministic node-level assignment.
- Configurable maximum number of levels.
- Search, insertion, and deletion by key.
- Copying and clearing the structure.
- Console menu for interactive testing.

## Running the Project

1. Clone the repository:

   ```bash
   git clone https://github.com/ttsnnn/skip-list-implementation.git
   ```

2. Navigate to the project directory:

   ```bash
   cd skip-list-implementation
   ```

3. Compile the source file using a C++ compiler:

   ```bash
   g++ main.cpp -o skip_list
   ```

4. Run the program:

   ```bash
   ./skip_list
   ```

   On Windows:

   ```bash
   skip_list.exe
   ```

## Academic Context

This project was developed as part of Laboratory Assignment No. 2 for the course **Discrete Structures**.

**Topic:** Skip List.

**Objective:** To study the memory representation of a multi-level linked list and implement its basic operations and configuration strategies in C++.

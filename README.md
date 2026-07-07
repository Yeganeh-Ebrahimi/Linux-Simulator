# Linux File System Navigation Simulator (C++)

A custom terminal-like Linux File System Simulator written in **C++**. This project focuses on demonstrating complex data structures by simulating core shell commands (`cd`, `ls`, `pwd`, `mkdir`, `touch`, `rm`, and `history`) and maintaining an interactive directory tree hierarchy entirely in memory.

## Core Data Structures Implemented

Unlike standard applications that rely on built-in containers, this simulator is built entirely from scratch using fundamental data structures:

1. **Left-Child Right-Sibling (LCRS) Tree (`DirectoryNode`)**: Used to represent the hierarchical file system structure. Each folder or file is a node where `child` points to its first sub-item, and `sibling` links to the next item within the same directory.
2. **Stack via Singly Linked List (`PathList`)**: Handles current working directory navigation (`pwd`). Moving into directories pushes elements onto the path list, while running `cd ..` pops the last element.
3. **Queue via Singly Linked List (`History`)**: Implements a First-In-First-Out (FIFO) queue to log every entered shell command and display them sequentially via the `history` command.

## Supported Commands

The interactive shell fully simulates real Bash behavior and distinct styling for directories:
- `ls`: Lists all contents in the current path. Folders are appended with a trailing `/` (e.g., `Documents/`) to distinguish them from files.
- `cd [path]`: Navigates through the file system. Supports relative paths, absolute paths (starting with `/`), `..` (parent directory), and `~` (home directory). Prevents entering files.
- `pwd`: Prints the absolute path from the root.
- `mkdir [name]`: Creates a new directory if the name is not taken.
- `touch [name]`: Generates a new file entity within the current directory.
- `rm [name]`: Removes a file or an empty directory safely.
- `history`: Outputs a numbered log of all commands executed in the current session.
- `exit`: Terminates the interactive shell session.

## Pre-built Directory Hierarchy
Upon launch, the system automatically bootstraps a standard Linux directory layout:
```text
/ (root)
├── bin/
├── etc/
├── tmp/
├── var/
└── home/
    ├── guest/
    │   └── Downloads/
    └── user/
        ├── file1.txt
        ├── file2.txt
        └── Documents/
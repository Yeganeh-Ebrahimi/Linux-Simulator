# Advanced Linux File System Navigation Simulator (C++)

A highly optimized and enhanced Linux File System Simulator written in **C++** that mimics terminal core behaviors. This iteration introduces complete database serialization, allowing users to save and load their custom memory directory structures directly to and from flat text files.

## Implemented Data Structures & Mechanisms

This project demonstrates strong software engineering foundations by managing structural data without external dependencies:

1. **Left-Child Right-Sibling (LCRS) Tree (`DirectoryNode`)**: Organizes files and folders hierarchically in volatile memory.
2. **Custom Stack (`Stack`)**: Handcrafted LIFO structure managing the path traversal history. It features an advanced `PathVector()` tracer that reverses stack trace elements to reconstruct fully qualified paths for the `pwd` command.
3. **Queue (`History`)**: A custom FIFO logging chain recording command activity during runtime sessions.
4. **Tree Serialization & Deserialization (`save` / `load`)**: Uses depth-based indentation mapping to convert the in-memory graph tree into a sequential text file structure and correctly rebuilds it back into memory upon execution.

## Extended Command Shell

The shell accurately parses arguments and includes strict validation rules:
- `ls`: Renders current folder items.
- `cd [path]`: Supports relative stepping, structural popping via `..`, and absolute indexing (starting with `/`).
- `pwd`: Evaluates the current active directory path dynamically.
- `mkdir [name]` / `touch [name]`: Allocation units for adding distinct child nodes.
- `rm [name]`: Safely destroys empty nodes while linking surrounding leaf components.
- `save [filename]`: Persists the current session tree layout into a structured text database file.
- `load [filename]`: Performs a deep cleanup of the live tree context (`deleteDirectoryTree`) and parses the specified save file to mount the stored workspace.
- `history`: Outputs sequentially logged commands.
- `exit`: Terminates execution.

## Building and Launching

Compile using a modern C++ compiler supporting C++11 benchmarks:

1. **Compile:**
   ```bash
   g++ main.cpp -o LinuxShell

2. **Run:**
   LinuxShell.exe 
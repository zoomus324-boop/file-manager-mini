# File Manager Mini

A simple command-line file manager written in C for Ubuntu Linux.

This project demonstrates fundamental C programming concepts and Linux filesystem operations through a terminal-based application.

## Features

- Display the current working directory.
- List files and directories.
- Navigate between directories.
- View file information, including type, size, and permissions.
- Create new files.
- Create new directories.
- Copy files.
- Rename and move files or directories.
- Delete files.
- Delete empty directories.

## Technologies

- **Language:** C
- **Standard:** C11
- **Operating System:** Ubuntu Linux
- **Compiler:** GCC
- **APIs:** POSIX / Linux filesystem APIs

## Project Structure

```text
file-manager-mini/
├── src/
│   └── main.c
├── README.md
└── .gitignore
```

## Requirements

- Ubuntu Linux
- GCC compiler

## Build

Clone the repository:

```bash
git clone https://github.com/zoomus324-boop/file-manager-mini.git
```

Navigate to the project directory:

```bash
cd file-manager-mini
```

Compile the program:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o file_manager
```

## Run

```bash
./file_manager
```

## Technical Concepts

This project practices:

- C functions and pointers.
- String handling and user input.
- Directory operations using `opendir()` and `readdir()`.
- Current directory management using `getcwd()` and `chdir()`.
- File metadata using `stat()`.
- File creation and reading/writing.
- File copying using buffers.
- File and directory operations using POSIX APIs.
- Basic error handling.

## Limitations

- Directory copying is not supported.
- Only empty directories can be deleted.
- The application does not provide a graphical interface.
- Error handling is designed for basic learning scenarios, not production use.

## Learning Objectives

Understand how C programs interact with the Linux filesystem and implement basic file management operations using standard C and POSIX APIs.

---

**Project:** Mini-Lab 3 — File Manager Mini  
**Phase:** Y1 Engineering Foundation  
**Status:** Educational Project

# Task Tracker CLI (C++)

A simple **Command Line Interface (CLI)** application in **C++** to track and manage your tasks.  
It stores tasks in a `tasks.json` file without relying on external libraries — only standard C++ and file I/O.

---

## Features
- **Add tasks**
- **Update tasks**
- **Delete tasks**
- **Mark tasks** as `todo`, `in-progress`, or `done`
- **List** all tasks or filter by status
- Stores tasks in a `tasks.json` file in JSON format
- Automatically creates the file if it doesn’t exist
- Handles missing files and invalid inputs gracefully

---

## Task Properties
Each task contains:
- `id` — Unique task identifier  
- `description` — Short description of the task  
- `status` — `todo`, `in-progress`, or `done`  
- `createdAt` — Creation timestamp (ISO format)  
- `updatedAt` — Last updated timestamp

---

## Requirements
- g++ (C++11 or later)
- Linux, macOS, or Windows terminal

---

## Installation
1. **Clone or download** this repository.
2. Compile the program:
g++ task-cli.cpp -o task-cli

3. You’re ready to run it!

---

## Usage

| Command             | Description                         | Example                               |
|---------------------|-----------------------------------|-------------------------------------|
| `add <desc>`        | Add a new task                    | `./task-cli add "Buy groceries"`    |
| `update <id> <desc>`| Update a task by ID               | `./task-cli update 1 "New desc"`    |
| `delete <id>`       | Delete a task by ID               | `./task-cli delete 1`                |
| `mark-in-progress <id>` | Mark task as in-progress        | `./task-cli mark-in-progress 2`     |
| `mark-done <id>`    | Mark task as done                 | `./task-cli mark-done 2`             |
| `list`              | List all tasks                   | `./task-cli list`                    |
| `list todo`         | List tasks with status todo       | `./task-cli list todo`               |
| `list in-progress`  | List tasks in progress            | `./task-cli list in-progress`        |
| `list done`         | List tasks marked done            | `./task-cli list done`               |

---

## Error Handling
- If `tasks.json` is missing, it is created automatically.
- If an invalid task ID is given, an error message is shown.
- If an invalid command is used, usage instructions are displayed.

---

# Student Management System (C)

A beginner-friendly, menu-driven Student Management System built with C. It lets you add, view, search, update, and delete student records. Records are stored in a local binary file so they remain available after the program closes.

## Features

- Add a student with roll number, name, age, and marks
- Display all saved student records
- Search by roll number
- Update a student's details
- Delete a student record
- Prevent duplicate roll numbers
- Basic input validation
- Persistent storage using file handling

## Requirements

- GCC (or another C compiler)
- Windows, Linux, or macOS terminal

## Compile and run

### Windows (GCC / MinGW)

```bash
gcc main.c -o student
student.exe
```

### Linux / macOS

```bash
gcc main.c -o student
./student
```

## Files created while running

- `students.dat` — stores student records
- `temp.dat` — temporary file used during deletion

These files are intentionally excluded from Git using `.gitignore`, because they contain local runtime data.

## Concepts used

- Variables and data types
- `if`, `switch`, and loops
- Functions
- Structures (`struct`)
- Arrays and strings
- File handling (`fopen`, `fread`, `fwrite`, `fseek`, `fclose`)

## Project structure

```text
Student-Management-System/
├── main.c
├── README.md
└── .gitignore
```

## Future improvements

- Sort students by marks
- Calculate grades and class average
- Export student reports
- Add a login system

## Author

Add your name and GitHub profile here.

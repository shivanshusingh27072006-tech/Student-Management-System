# Student Management System (C++)

A console-based student record manager using a CSV file for persistence.

## Features
- Add a student record.
- List all records.
- Search by student ID.
- Delete by student ID.
- Stores data in `students.csv` in the current working directory.

## Compile and run
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o student_manager
./student_manager
```
On Windows run `student_manager.exe`. Keep a backup of `students.csv` if it contains records you need.

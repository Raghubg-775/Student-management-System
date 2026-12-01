# Student Management System

A simple console-based student record manager written in C++. Records are stored
in a local binary file.

## Features

- Add student records with a unique roll number
- Display all saved students
- Search for a student by roll number
- Update a student's name, department, and marks
- Delete a student record

## Build and run

You need a C++ compiler such as GCC.

```sh
g++ -std=c++17 "Student mangement system.cpp" -o student-management
./student-management
```

On Windows, run `student-management.exe` after compiling:

```powershell
g++ -std=c++17 "Student mangement system.cpp" -o student-management.exe
.\student-management.exe
```

## Data storage

The program creates `students.dat` in its current working directory and keeps
student records there between runs.
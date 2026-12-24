
# Library Management System in C++

A console-based Library Management System developed as an academic OOP project at NED University, demonstrating the practical implementation of Object-Oriented Programming concepts.

## Features

- Admin and member login
- Member registration and profile management
- Add, update and remove resources
- Search books by title, author and category
- Borrow and return resources
- Borrowing history and overdue tracking
- Fine calculation
- Library reports
- File handling for data storage

## OOP Concepts

- Classes and Objects
- Encapsulation
- Inheritance
- Runtime Polymorphism
- Function Overriding
- Virtual Functions
- Constructors and Destructors
- Friend Class
- Association

## Programming Concepts

- Exception Handling
- Arrays and Dynamic Arrays
- Dynamic Memory Allocation
- Pointers
- File Handling
- Date and Time Handling
- Modular Programming

## UML Class Diagrams

### Part 1

<img width="1290" height="915" alt="UML_Part1" src="https://github.com/user-attachments/assets/5b2c3b74-9924-4c50-8bff-d20c4673ab64" />


### Part 2



## Build and Run

Open the project folder in VS Code.

Navigate to the source code folder:

```bash
cd G4-3
```
<img width="1702" height="918" alt="UML_Part2" src="https://github.com/user-attachments/assets/e1c645c3-149e-41d5-a3d1-ef25008af445" />

Compile all source files:

```bash
g++ User.cpp Member.cpp Admin.cpp Resource.cpp Book.cpp BorrowingTransaction.cpp Library.cpp main.cpp -o library
```

Run on Windows:

```powershell
.\library.exe
```

On first launch, create an admin account to access the system.

## Technologies

C++ | Visual Studio Code | Git | GitHub

## Limitations

Console-based academic application with basic authentication and known limitations in fine calculation and input validation.

# School Management System

A C++ console program that stores classes and the students in each class, then lets you edit them.

## Features

- Enter the number of classes and students per class.
- Add or remove classes and students later.
- Shows everything in a formatted table.
- Rejects invalid input and asks again, and confirms before deleting.

## Run

```
g++ main.cpp -o school
./school
```

## Example

![Menu](images/menu.png)

![Class and students list](images/table.png)

```
Enter the number of classes: 2
Enter the number of students per class: 2

Enter student 1 name in class 1: Alice
Enter student 2 name in class 1: Bob
Enter student 1 name in class 2: Carla
Enter student 2 name in class 2: Daniel

Class 1:
   1. Alice
   2. Bob
Class 2:
   1. Carla
   2. Daniel

========== MENU ==========
1) Add classes
2) Add students
3) Remove classes
4) Remove students
5) Exit
```

## Notes

Dynamic 2D array (`string**`), manual memory management with `new` and `delete`, and input validation with `cin.fail()`.

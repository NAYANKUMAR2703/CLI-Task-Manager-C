# OPEN SOURCE BUG FIX REPORT

**Student Name:** Nayan Kumar  
**Registration No.:** PIET26AD040  
**Course:** B.Tech (1st Year)  
**Batch:** H2  
**Institution:** Poornima Institute of Engineering and Technology (PIET), Jaipur  
**Department:** Department of Applied Sciences  
**Language:** C Programming

## 1. Project Overview

The project is a Command-Line Interface (CLI) Task Manager written in C. It allows a user to add tasks with an integer ID and a text description, and to view saved tasks. The program demonstrates structures and file handling through functions such as `fopen()`, `fprintf()`, and `fgets()`.

## 2. Bug Identification

An input-handling bug occurs in the original `addTask()` function when `scanf()` is followed by `fgets()`.

- **Expected behavior:** After entering a task ID, the program waits for the task description.
- **Actual behavior:** The description input is skipped and an empty description may be saved.

## 3. Root Cause Analysis

The original code reads the task ID using:

```c
scanf("%d", &newTask.id);
fgets(newTask.description, 100, stdin);
```

When the user enters an ID and presses Enter, `scanf()` reads the integer but leaves the newline character in the input stream. The next `fgets()` reads that newline immediately, so it does not wait for the description.

## 4. Bug Resolution and Implementation

The corrected program consumes the remainder of the numeric input line before reading the description. It also removes the newline that `fgets()` may store.

```c
if (scanf("%d", &newTask.id) != 1) {
    printf("Invalid task ID.\\n");
    clearInputBuffer();
    return;
}
clearInputBuffer();

printf("Enter Task Description: ");
fgets(newTask.description, sizeof(newTask.description), stdin);
newTask.description[strcspn(newTask.description, "\\n")] = '\\0';
```

The helper function reads and discards characters until the newline or end-of-file is reached. This is more robust than calling `getchar()` only once because it also handles extra characters typed after the integer.

## 5. Testing

Suggested manual test:

1. Compile `main.c` using GCC.
2. Select **Add Task**.
3. Enter task ID `101`.
4. Enter description `Complete C programming assignment`.
5. Select **View Tasks**.
6. Confirm that the ID and complete description appear in the task list and in `tasks.txt`.

## 6. Conclusion

The input-buffer issue has been addressed in the corrected implementation. The project demonstrates how input functions, structures, and file handling work together in a simple C application.

**Repository:** https://github.com/NAYANKUMAR2703/CLI-Task-Manager-C

*Note: Add screenshots of successful compilation, program execution, and the GitHub repository before submitting the final printed report.*

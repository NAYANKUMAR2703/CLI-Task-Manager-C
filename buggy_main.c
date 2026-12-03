#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task {
    int id;
    char description[100];
};

void addTask(void) {
    FILE *file = fopen("tasks.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Task newTask;
    printf("Enter Task ID: ");
    scanf("%d", &newTask.id);

    printf("Enter Task Description: ");
    /* BUG: scanf leaves the newline in stdin; fgets reads it immediately. */
    fgets(newTask.description, 100, stdin);

    fprintf(file, "%d,%s", newTask.id, newTask.description);
    fclose(file);
    printf("Task added successfully!\n");
}

void viewTasks(void) {
    FILE *file = fopen("tasks.txt", "r");
    if (file == NULL) {
        printf("No tasks found. Please add a task first.\n");
        return;
    }

    char line[150];
    printf("\n--- Task List ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    fclose(file);
}

int main(void) {
    int choice;
    while (1) {
        printf("\n1. Add Task\n2. View Tasks\n3. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice!\n");
            return 1;
        }

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}

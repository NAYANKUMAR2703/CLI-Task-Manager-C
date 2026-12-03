#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task {
    int id;
    char description[100];
};

/* Discard the rest of the current input line after scanf. */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

void addTask(void) {
    FILE *file = fopen("tasks.txt", "a");
    if (file == NULL) {
        printf("Error opening tasks.txt!\n");
        return;
    }

    struct Task newTask;

    printf("Enter Task ID: ");
    if (scanf("%d", &newTask.id) != 1) {
        printf("Invalid task ID. Please enter an integer.\n");
        clearInputBuffer();
        fclose(file);
        return;
    }
    clearInputBuffer();

    printf("Enter Task Description: ");
    if (fgets(newTask.description, sizeof(newTask.description), stdin) == NULL) {
        printf("Could not read task description.\n");
        fclose(file);
        return;
    }

    newTask.description[strcspn(newTask.description, "\n")] = '\0';

    if (newTask.description[0] == '\0') {
        printf("Task description cannot be empty.\n");
        fclose(file);
        return;
    }

    fprintf(file, "%d, %s\n", newTask.id, newTask.description);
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
            printf("Invalid choice. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                viewTasks();
                break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

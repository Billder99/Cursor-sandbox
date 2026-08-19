#include "task.h"

#include <stdio.h>
#include <string.h>

#define TASK_FILE_PATH "tasks.txt"

static void print_tasks(const TaskList *list) {
    size_t index;

    if (list->count == 0) {
        printf("No tasks yet.\n");
        return;
    }

    for (index = 0; index < list->count; index++) {
        printf("%zu. [%c] (P%d) %s\n",
               index + 1,
               list->items[index].completed ? 'x' : ' ',
               list->items[index].priority,
               list->items[index].title);
    }
}

static void print_menu(void) {
    printf("\nTask List\n");
    printf("1. Add task\n2. List tasks\n3. Complete task\n4. Remove task\n5. Set priority\n6. Sort by priority\n7. Save and quit\n");
    printf("Choose an option: ");
}

static int read_index(size_t *index) {
    unsigned int one_based_index;

    if (scanf("%u", &one_based_index) != 1 || one_based_index == 0) {
        while (getchar() != '\n') {
        }
        return 0;
    }

    *index = one_based_index - 1;
    return 1;
}

int main(void) {
    TaskList list;
    char title[TASK_TITLE_LENGTH];
    int option;
    int priority;
    size_t index;

    task_list_init(&list);
    if (task_list_load(&list, TASK_FILE_PATH) == 0) {
        printf("No saved tasks found. Starting fresh.\n");
    }
    printf("Hello from the Task List lab!\n");

    do {
        print_menu();
        if (scanf("%d", &option) != 1) {
            while (getchar() != '\n') {
            }
            printf("Please enter a number from 1 to 7.\n");
            continue;
        }
        getchar();

        switch (option) {
        case 1:
            printf("Task title: ");
            if (fgets(title, sizeof(title), stdin) == NULL) {
                return 1;
            }
            title[strcspn(title, "\n")] = '\0';
            if (task_list_add(&list, title)) {
                task_list_save(&list, TASK_FILE_PATH);
                printf("Task added.\n");
            } else {
                printf("Could not add task.\n");
            }
            break;
        case 2:
            print_tasks(&list);
            break;
        case 3:
            printf("Task number to complete: ");
            if (read_index(&index) && task_list_complete(&list, index)) {
                task_list_save(&list, TASK_FILE_PATH);
                printf("Task completed.\n");
            } else {
                printf("Invalid task number.\n");
            }
            break;
        case 4:
            printf("Task number to remove: ");
            if (read_index(&index) && task_list_remove(&list, index)) {
                task_list_save(&list, TASK_FILE_PATH);
                printf("Task removed.\n");
            } else {
                printf("Invalid task number.\n");
            }
            break;
        case 5:
            printf("Task number to prioritize: ");
            if (read_index(&index)) {
                printf("Priority (1=Low, 2=Normal, 3=High): ");
                if (scanf("%d", &priority) != 1) {
                    while (getchar() != '\n') {
                    }
                    printf("Invalid priority.\n");
                    break;
                }
                getchar();
                if (task_list_set_priority(&list, index, priority)) {
                    task_list_save(&list, TASK_FILE_PATH);
                    printf("Priority updated.\n");
                } else {
                    printf("Invalid task number.\n");
                }
            } else {
                printf("Invalid task number.\n");
            }
            break;
        case 6:
            if (task_list_sort_by_priority(&list)) {
                task_list_save(&list, TASK_FILE_PATH);
                printf("Tasks sorted by priority.\n");
            } else {
                printf("Could not sort tasks.\n");
            }
            break;
        case 7:
            task_list_save(&list, TASK_FILE_PATH);
            printf("Goodbye.\n");
            break;
        default:
            printf("Please enter a number from 1 to 7.\n");
            break;
        }
    } while (option != 7);

    return 0;
}

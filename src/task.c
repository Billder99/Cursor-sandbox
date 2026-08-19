#include "task.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int clamp_priority(int priority) {
    if (priority < 1) {
        return 1;
    }
    if (priority > 3) {
        return 3;
    }
    return priority;
}

void task_list_init(TaskList *list) {
    list->count = 0;
}

int task_list_add(TaskList *list, const char *title) {
    return task_list_add_with_priority(list, title, 2);
}

int task_list_add_with_priority(TaskList *list, const char *title, int priority) {
    Task *task;

    if (list->count >= TASK_CAPACITY || title == NULL || title[0] == '\0') {
        return 0;
    }

    task = &list->items[list->count];
    strncpy(task->title, title, TASK_TITLE_LENGTH - 1);
    task->title[TASK_TITLE_LENGTH - 1] = '\0';
    task->completed = 0;
    task->priority = clamp_priority(priority);
    list->count++;
    return 1;
}

int task_list_complete(TaskList *list, size_t index) {
    if (index >= list->count) {
        return 0;
    }

    list->items[index].completed = 1;
    return 1;
}

int task_list_remove(TaskList *list, size_t index) {
    if (index >= list->count) {
        return 0;
    }

    if (index + 1 < list->count) {
        memmove(&list->items[index], &list->items[index + 1], (list->count - index - 1) * sizeof(Task));
    }
    list->count--;
    return 1;
}

int task_list_set_priority(TaskList *list, size_t index, int priority) {
    if (index >= list->count) {
        return 0;
    }

    list->items[index].priority = clamp_priority(priority);
    return 1;
}

int task_list_sort_by_priority(TaskList *list) {
    size_t i;
    size_t j;

    if (list == NULL) {
        return 0;
    }

    for (i = 0; i < list->count; i++) {
        for (j = i + 1; j < list->count; j++) {
            if (list->items[j].priority > list->items[i].priority) {
                Task temp = list->items[i];
                list->items[i] = list->items[j];
                list->items[j] = temp;
            }
        }
    }

    return 1;
}

int task_list_save(const TaskList *list, const char *path) {
    FILE *file;
    size_t index;

    if (list == NULL || path == NULL) {
        return 0;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return 0;
    }

    for (index = 0; index < list->count; index++) {
        fprintf(file, "%d|%d|%s\n", list->items[index].completed, list->items[index].priority, list->items[index].title);
    }

    fclose(file);
    return 1;
}

int task_list_load(TaskList *list, const char *path) {
    FILE *file;
    char line[TASK_TITLE_LENGTH + 32];

    if (list == NULL || path == NULL) {
        return 0;
    }

    task_list_init(list);
    file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char *completed_str;
        char *priority_str;
        char *title;
        char *endptr;
        long completed;
        long priority;

        completed_str = strtok(line, "|");
        if (completed_str == NULL) {
            continue;
        }
        priority_str = strtok(NULL, "|");
        title = strtok(NULL, "\r\n");
        if (priority_str == NULL || title == NULL) {
            continue;
        }

        completed = strtol(completed_str, &endptr, 10);
        if (*endptr != '\0') {
            continue;
        }

        priority = strtol(priority_str, &endptr, 10);
        if (*endptr != '\0') {
            continue;
        }

        if (list->count >= TASK_CAPACITY || title[0] == '\0') {
            continue;
        }

        strncpy(list->items[list->count].title, title, TASK_TITLE_LENGTH - 1);
        list->items[list->count].title[TASK_TITLE_LENGTH - 1] = '\0';
        list->items[list->count].completed = (int)completed;
        list->items[list->count].priority = clamp_priority((int)priority);
        list->count++;
    }

    fclose(file);
    return 1;
}

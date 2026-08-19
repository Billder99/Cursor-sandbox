#ifndef TASK_H
#define TASK_H

#include <stddef.h>

#define TASK_TITLE_LENGTH 80
#define TASK_CAPACITY 100

typedef struct {
    char title[TASK_TITLE_LENGTH];
    int completed;
    int priority;
} Task;

typedef struct {
    Task items[TASK_CAPACITY];
    size_t count;
} TaskList;

void task_list_init(TaskList *list);
int task_list_add(TaskList *list, const char *title);
int task_list_add_with_priority(TaskList *list, const char *title, int priority);
int task_list_complete(TaskList *list, size_t index);
int task_list_remove(TaskList *list, size_t index);
int task_list_set_priority(TaskList *list, size_t index, int priority);
int task_list_sort_by_priority(TaskList *list);
int task_list_save(const TaskList *list, const char *path);
int task_list_load(TaskList *list, const char *path);

#endif

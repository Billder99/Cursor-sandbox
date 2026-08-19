#include "task.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    TaskList list;
    char path[L_tmpnam];
    TaskList loaded;
    FILE *file;

    task_list_init(&list);
    assert(list.count == 0);
    assert(task_list_add(&list, "Learn VS Code") == 1);
    assert(list.count == 1);
    assert(strcmp(list.items[0].title, "Learn VS Code") == 0);
    assert(list.items[0].completed == 0);
    assert(list.items[0].priority == 2);
    assert(task_list_complete(&list, 0) == 1);
    assert(list.items[0].completed == 1);
    assert(task_list_complete(&list, 1) == 0);
    assert(task_list_set_priority(&list, 0, 3) == 1);
    assert(list.items[0].priority == 3);
    assert(task_list_remove(&list, 0) == 1);
    assert(list.count == 0);
    assert(task_list_add_with_priority(&list, "Keep testing", 1) == 1);
    assert(task_list_add_with_priority(&list, "Review the diff", 3) == 1);
    assert(list.items[0].priority == 1);
    assert(list.items[1].priority == 3);
    assert(task_list_sort_by_priority(&list) == 1);
    assert(list.items[0].priority == 3);
    assert(strcmp(list.items[0].title, "Review the diff") == 0);
    assert(task_list_remove(&list, 0) == 1);
    assert(strcmp(list.items[0].title, "Keep testing") == 0);

    tmpnam(path);
    assert(task_list_save(&list, path) == 1);

    task_list_init(&loaded);
    assert(task_list_load(&loaded, path) == 1);
    assert(loaded.count == 1);
    assert(strcmp(loaded.items[0].title, "Keep testing") == 0);
    assert(loaded.items[0].completed == 0);
    assert(loaded.items[0].priority == 1);

    file = fopen(path, "w");
    if (file != NULL) {
        fclose(file);
    }
    task_list_init(&loaded);
    assert(task_list_load(&loaded, path) == 1);
    assert(loaded.count == 0);

    return 0;
}

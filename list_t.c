#include <stdio.h>
#include "list_t.h"

int main(void) {
    list_t list = list_create();
    void *removed = NULL;
    size_t i;

    for (i = 1; i <= 5; i++) {
        list = list_append(list, (void *)i);
    }

    list = list_remove(list, 1, &removed);
    printf("Removed: %lu\n", (unsigned long)(size_t)removed);

    for (i = 0; i < list_size(list); i++) {
        printf("list[%lu] = %lu\n", (unsigned long)i, (unsigned long)(size_t)list_get(list, i));
    }

    list_destroy(list);
    return 0;
}

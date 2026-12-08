#ifndef LIST_T_H
#define LIST_T_H

#include <stddef.h>

typedef struct list_node *list_t;

list_t list_create(void);
list_t list_append(list_t list, void *data);
list_t list_remove(list_t list, size_t index, void **removed);
size_t list_size(list_t list);
void *list_get(list_t list, size_t index);
void list_destroy(list_t list);

#endif

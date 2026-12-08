#include <stdlib.h>
#include "list_t.h"

struct list_node {
    void *data;
    struct list_node *next;
};

list_t list_create(void) {
    return NULL;
}

list_t list_append(list_t list, void *data) {
    struct list_node *node = malloc(sizeof(struct list_node));
    if (!node) {
        return list;
    }
    node->data = data;
    node->next = NULL;

    if (!list) {
        return node;
    }

    struct list_node *curr = list;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = node;
    return list;
}

list_t list_remove(list_t list, size_t index, void **removed) {
    if (!list) {
        if (removed) *removed = NULL;
        return NULL;
    }

    if (index == 0) {
        struct list_node *next_head = list->next;
        if (removed) *removed = list->data;
        free(list);
        return next_head;
    }

    struct list_node *curr = list;
    for (size_t i = 0; i < index - 1 && curr->next != NULL; i++) {
        curr = curr->next;
    }

    if (!curr->next) {
        if (removed) *removed = NULL;
        return list;
    }

    struct list_node *target = curr->next;
    curr->next = target->next;
    if (removed) *removed = target->data;
    free(target);
    return list;
}

size_t list_size(list_t list) {
    size_t count = 0;
    struct list_node *curr = list;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

void *list_get(list_t list, size_t index) {
    struct list_node *curr = list;
    for (size_t i = 0; i < index && curr != NULL; i++) {
        curr = curr->next;
    }
    return curr ? curr->data : NULL;
}

void list_destroy(list_t list) {
    while (list != NULL) {
        struct list_node *next = list->next;
        free(list);
        list = next;
    }
}

#include <stdlib.h>
#include <string.h>
#include "heap_t.h"

static void *ele_at(heap_t *h, size_t idx) {
    return (unsigned char *)h->eles + (idx * h->ele_size);
}

static void swap_eles(heap_t *h, size_t i, size_t j) {
    unsigned char *tmp = malloc(h->ele_size);
    if (!tmp) {
        return;
    }
    memcpy(tmp, ele_at(h, i), h->ele_size);
    memcpy(ele_at(h, i), ele_at(h, j), h->ele_size);
    memcpy(ele_at(h, j), tmp, h->ele_size);
    free(tmp);
}

static void sift_up(heap_t *h, size_t idx) {
    while (idx > 0) {
        size_t parent = (idx - 1) / 2;
        if (h->gt(ele_at(h, idx), ele_at(h, parent))) {
            swap_eles(h, idx, parent);
            idx = parent;
        } else {
            break;
        }
    }
}

static void sift_down(heap_t *h, size_t idx) {
    while (1) {
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;
        size_t best = idx;

        if (left < h->num_eles && h->gt(ele_at(h, left), ele_at(h, best))) {
            best = left;
        }
        if (right <= h->num_eles && h->gt(ele_at(h, right), ele_at(h, best))) {
            best = right;
        }

        if (best != idx) {
            swap_eles(h, idx, best);
            idx = best;
        } else {
            break;
        }
    }
}

heap_t heap(size_t ele_size, bool (*gt)(void *, void *)) {
    heap_t h;
    h.ele_size = ele_size;
    h.num_eles = 0;
    h.capacity = 4;
    h.gt = gt;
    h.eles = calloc(h.capacity, h.ele_size);
    return h;
}

void insert(heap_t *heap, void *ele_ptr) {
    if (heap->num_eles == heap->capacity) {
        size_t new_cap = heap->capacity * 2;
        void *new_buf = malloc(new_cap * heap->ele_size);
        if (!new_buf) {
            return;
        }
        memcpy(new_buf, heap->eles, heap->capacity);
        free(heap->eles);
        heap->eles = new_buf;
        heap->capacity = new_cap;
    }

    memcpy(ele_at(heap, heap->num_eles), ele_ptr, heap->ele_size);
    sift_up(heap, heap->num_eles);
    heap->num_eles++;
}

void *maxpop(heap_t *heap) {
    void *res;

    if (heap->num_eles == 0) {
        return NULL;
    }

    res = malloc(heap->ele_size);
    if (!res) {
        return NULL;
    }
    memcpy(res, ele_at(heap, 0), heap->ele_size);

    heap->num_eles--;
    if (heap->num_eles > 0) {
        memcpy(ele_at(heap, 0), ele_at(heap, heap->num_eles), heap->ele_size);
        sift_down(heap, 0);
    }

    return res;
}

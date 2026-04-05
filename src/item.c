#include <stdlib.h>
#include "../include/item.h"

#include <string.h>

#include "../include/likely_unlikely.h"

void item_destroy(Item* item) {
    if (item == NULL) return;
    free(item->key);
}

ItemStatus item_copy(Item* dest, const Item* src) {
    if (unlikely(dest == NULL || src == NULL)) return ITEM_NULL;

    free(dest->key);
    dest->key = NULL;

    if (src->key != NULL) {
        dest->key = strdup(src->key);
        if (unlikely(dest->key == NULL)) return ITEM_MALLOC_FAILED;
    }

    dest->value = src->value;
    return ITEM_OK;
}

inline int item_compare(const void* a, const void* b) {
    const Item* ia = a;
    const Item* ib = b;
    if (unlikely(ia->key == NULL || ib->key == NULL)) return 0; //UB D:
    return strcmp(ia->key, ib->key);
}

inline int item_compare_key(const void* key_ptr, const void* item_ptr) {
    const char* key = *(const char**)key_ptr;
    const Item* item = item_ptr;
    if (unlikely(key == NULL || item->key == NULL)) return 0; //UB D:
    return strcmp(key, item->key);
}
#include "../include/vector_item.h"
#include "../include/vector.h"
#include "../include/item.h"

IMPL_VECTOR(Item, Item)

VectorStatus copy_vector_Item(Vector_Item* dest, const Vector_Item* src, bool deep) {
    if (unlikely(src == NULL || dest == NULL)) return VECTOR_NULL;
    if (src == dest) return VECTOR_OK;
    Vector_Item temp = {.data = NULL, .len = 0, .cap = src->cap};

    temp.data = malloc(src->cap * sizeof(Item));
    if (unlikely(!temp.data)) return VECTOR_ALLOC_FAILED;

    if (deep) {
        for (size_t i = 0; i < src->len; i++) {
            ItemStatus res = item_copy(&temp.data[i], &src->data[i]);
            if (unlikely(res != ITEM_OK)) {
                for (size_t j = 0; j < i; j++) item_destroy(&temp.data[j]);
                free(temp.data);
                return res == ITEM_MALLOC_FAILED ? VECTOR_ALLOC_FAILED : VECTOR_NULL;
            }
        }
    } else {
        memcpy(temp.data, src->data, src->len * sizeof(Item));
    }
    temp.len = src->len;

    if (dest->data != NULL) {
        if (deep) {
            for (size_t i = 0; i < dest->len; i++) item_destroy(&dest->data[i]);
        }
        free(dest->data);
    }

    dest->data = temp.data;
    dest->len = temp.len;
    dest->cap = temp.cap;

    return VECTOR_OK;
}

void destroy_vector_Item(Vector_Item* vec, bool free_data) {
    if (unlikely(vec == NULL)) return;

    destroy_vector_Inner_Item(vec, free_data, item_destroy);
}


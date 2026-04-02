#include "../include/bisort.h"

#include <stdlib.h>
#include <string.h>

#include "../include/likely_unlikely.h"

static size_t binary_search_pos(void* base, size_t num, size_t size,  const void* key, compar compar) {
    size_t low = 0;
    size_t high = num;
    while (low < high) {
       size_t mid = low + (high - low) / 2;
       void* mid_el = (char*)base + mid * size;
       int cmp = compar(key, mid_el);
       if (cmp < 0) {
           high = mid;
       }
       else {
           low = mid + 1;
       }
    }
    return low;
}

BISortStatus bisort(void* base, size_t num, size_t size, compar compar) {
    if (unlikely(base == NULL || num <= 1 || size == 0 || compar == NULL)) {
        return BISORT_NULL;
    }
    void* temp = malloc(size);
    if (unlikely(temp == NULL)) {
        return BISORT_MALLOC_FAILED;
    }

    for (size_t i = 1; i < num; i++) {
        void* current = (char*)base + i * size;
        size_t pos = binary_search_pos(base, i, size, current, compar);
        if (pos == i) continue;
        memcpy(temp, current, size);
        memmove(
            (char*)base + (pos + 1) * size,
            (char*)base + pos * size,
            (i - pos) * size
            );
        memcpy((char*)base + pos * size, temp, size);
    }
    free(temp);
    return BISORT_OK;
}

#ifndef BISORT_H
#define BISORT_H

#include <stddef.h>

typedef enum BISortStatus {
    BISORT_OK,
    BISORT_MALLOC_FAILED,
    BISORT_NULL
} BISortStatus;

typedef int (*compar)(const void*, const void*);

BISortStatus bisort(void* base, size_t num, size_t size, compar compar);


#endif //BISORT_H

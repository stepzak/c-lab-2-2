#ifndef VECTOR_H
#define VECTOR_H

#define MIN_VECTOR_CAP 2
#define max(a, b) ((a) > (b) ? (a) : (b))

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "likely_unlikely.h"

typedef enum {
    VECTOR_OK,
    VECTOR_ALLOC_FAILED,
    VECTOR_INDEX_OUT_OF_BOUNDS,
    VECTOR_NULL,
} VectorStatus;

#define DEFINE_VECTOR(P, T) \
    typedef struct Vector_##P { \
        size_t len; \
        size_t cap; \
        T* data; \
    } Vector_##P; \
    \
    Vector_##P* init_vector_##P(size_t capacity); \
    VectorStatus push_vector_##P(Vector_##P* vec, T item); \
    void destroy_vector_##P(Vector_##P* vec, bool free_data); \
    VectorStatus copy_vector_##P(Vector_##P* dest, const Vector_##P* src, bool deep); \
    VectorStatus get_vector_##P(Vector_##P* vec, size_t i, T* res); \
    VectorStatus get_vector_pointer_##P(Vector_##P* vec, size_t i, T** res);

#define IMPL_VECTOR(P, T) \
    Vector_##P* init_vector_##P(size_t capacity) { \
        Vector_##P* vec = malloc(sizeof(Vector_##P)); \
        if (unlikely(vec == NULL)) return NULL; \
        size_t cap = max(capacity, MIN_VECTOR_CAP); \
        T* data = malloc(sizeof(T)*cap); \
        if (unlikely(data == NULL)) { \
            free(vec); \
            return NULL; \
        } \
        vec->cap = cap; \
        vec->len = 0; \
        vec->data = data; \
        return vec; \
    } \
    \
    static void destroy_vector_Inner_##P(Vector_##P* vec, bool free_data, void (*destructor)(T*)) { \
        if(unlikely(vec == NULL)) return; \
        if (free_data) { \
            for(size_t i = 0; i < vec->len; i++) { \
                destructor(&vec->data[i]); \
            } \
        } \
        free(vec->data); \
        free(vec); \
   } \
   \
   static VectorStatus resize_vec_##P(Vector_##P* vec, size_t new_cap, bool free_data, void (*destructor)(T*)) { \
        if (unlikely(vec == NULL)) return VECTOR_NULL; \
        if (vec->len >= new_cap) { \
            if (free_data) { \
                for(size_t i = new_cap; i<vec->len; i++) { \
                    destructor(&vec->data[i]); \
                } \
            } \
        vec->len = vec->cap = new_cap; \
        } \
        else if(vec->cap < new_cap) { \
            T* new_data = realloc(vec->data, new_cap*sizeof(T)); \
            if (unlikely(new_data == NULL)) return VECTOR_ALLOC_FAILED; \
            vec->data = new_data; \
            vec->cap = new_cap; \
        } \
        return VECTOR_OK; \
   } \
   \
   VectorStatus push_vector_##P(Vector_##P* vec, T item) { \
        if (vec->len == vec->cap) { \
            VectorStatus res = resize_vec_##P(vec, vec->cap*2, false, NULL); \
            if (unlikely(res != VECTOR_OK)) return res; \
        } \
        vec->data[vec->len++] = item; \
        return VECTOR_OK; \
   } \
   \
   VectorStatus get_vector_##P(Vector_##P* vec, size_t i, T* res) { \
        if (unlikely(vec == NULL || res == NULL)) return VECTOR_NULL; \
        if (vec->len<=i) return VECTOR_INDEX_OUT_OF_BOUNDS; \
        *res = vec->data[i]; \
        return VECTOR_OK; \
   } \
   \
    VectorStatus get_vector_pointer_##P(Vector_##P* vec, size_t i, T** res) { \
        if (unlikely(vec == NULL || res == NULL)) return VECTOR_NULL; \
        if (vec->len<=i) return VECTOR_INDEX_OUT_OF_BOUNDS; \
        *res = &vec->data[i]; \
        return VECTOR_OK; \
    } \


#endif //VECTOR_H

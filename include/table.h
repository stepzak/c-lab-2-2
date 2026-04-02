#ifndef TABLE_H
#define TABLE_H

#include "vector_item.h"
#include <stdbool.h>


typedef struct Table {
    Vector_Item* data;
    bool is_sorted;
} Table;

typedef enum TableStatus {
    TABLE_OK,
    TABLE_NULL,
    TABLE_ALLOC_FAILED,
    TABLE_NOT_SORTED,
    TABLE_NOT_FOUND,
} TableStatus;

Table* table_init(size_t initial_capacity);
TableStatus table_insert(Table* table, const char* key, int value);
TableStatus table_update(Table* table, const char* key, int value);
TableStatus table_upsert(Table* table, const char* key, int value);
Item* table_find(Table* table, const char* key);
TableStatus table_sort(Table* table);
TableStatus table_load_from_file(Table* table, const char* filename);
TableStatus table_load_keys_interactive(Table* table, const char* filename);
void table_destroy(Table* table);

size_t table_size(const Table* table);
bool table_is_sorted(const Table* table);
void table_print(const Table* table);
void table_clear(Table* table);

#endif //TABLE_H

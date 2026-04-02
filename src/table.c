#include "../include/table.h"

#include <ctype.h>
#include <stdio.h>

#include "../include/bisort.h"
#include "../include/helpers.h"

Table *table_init(size_t initial_capacity) {
    Table *table = malloc(sizeof(Table));
    if (unlikely(!table)) {
        return NULL;
    }
    Vector_Item *items = init_vector_Item(initial_capacity);
    if (unlikely(!items)) {
        free(table);
        return NULL;
    }

    table->data = items;
    table->is_sorted = true;
    return table;
}

TableStatus table_insert(Table *table, const char *key, int value) {
    if (unlikely(!table || !key)) return TABLE_NULL;
    Item item = {.key = strdup(key), .value = value};
    if (!item.key) return TABLE_ALLOC_FAILED;
    if (push_vector_Item(table->data, item) != VECTOR_OK) {
        free(item.key);
        return TABLE_ALLOC_FAILED;
    }
    if (table_size(table) != 1) {
        table->is_sorted = false;
    }
    return TABLE_OK;
}

TableStatus table_update(Table *table, const char *key, int value) {
    if (unlikely(!table || !key)) return TABLE_NULL;
    Item *old = table_find(table, key);
    if (unlikely(!old)) return TABLE_NOT_FOUND;
    old->value = value;
    return TABLE_OK;
}

TableStatus table_upsert(Table *table, const char *key, int value) {
    if (unlikely(!table || !key)) return TABLE_NULL;
    Item *old = table_find(table, key);
    if (!old) return table_insert(table, key, value);
    return table_update(table, key, value);
}

Item* table_find(Table* table, const char* key) {
    if (unlikely(!table || !key)) return NULL;
    if (!table_is_sorted(table)) {
        fprintf(stderr, "\nWarning: table not sorted, using linear search\n");
        for (size_t i = 0; i < table_size(table); i++) {
            Item *item;
            get_vector_pointer_Item(table->data, i, &item);
            if (strcmp(item->key, key) == 0) {
                return item;
            }
        }
        return NULL;
    }
    char *key_ptr = (char *) key;
    return bsearch(&key_ptr, table->data->data,
                   table_size(table), sizeof(Item), item_compare_key);
}

TableStatus table_sort(Table *table) {
    if (unlikely(!table)) return TABLE_NULL;
    if (table_is_sorted(table)) return TABLE_OK;
    bisort(table->data->data, table_size(table), sizeof(Item), item_compare_key);
    table->is_sorted = true;
    return TABLE_OK;
}

TableStatus table_load_from_file(Table *table, const char *filename) {
    if (unlikely(!table || !filename)) return TABLE_NULL;
    if (table_size(table) > 0) return TABLE_NULL;
    FILE *file = fopen(filename, "r");
    if (unlikely(!file)) return TABLE_ALLOC_FAILED;

    char buffer[1024];
    char *key = NULL;
    size_t line_num = 0;
    TableStatus status = TABLE_OK;
    while (fgets(buffer, sizeof(buffer), file)) {
        char *line = trim(buffer);
        if (strlen(line) == 0) continue;
        if (line_num == 0) {
            key = strdup(trim(line));
            if (!key) {
                status = TABLE_ALLOC_FAILED;
                break;
            }
        } else {
            if (!key) {
                status = TABLE_NULL;
                break;
            }
            int val;
            if (sscanf(line, "%d", &val) != 1) {
                free(key);
                status = TABLE_NULL;
                break;
            }

            if (table_insert(table, key, val) != TABLE_OK) {
                free(key);
                status = TABLE_NOT_FOUND;
                break;
            }
            free(key);
            key = NULL;
        }
        line_num = 1 - line_num;
    }

    if (status == TABLE_OK && key != NULL) {
        fprintf(stderr, "\nError: key '%s' has no value\n", key);
        free(key);
        status = TABLE_NULL;
    }

    fclose(file);
    return status;
}


TableStatus table_load_keys_interactive(Table* table, const char* filename) {
    if (!table || !filename) return TABLE_NULL;

    FILE* f = fopen(filename, "r");
    if (!f) return TABLE_ALLOC_FAILED;

    char buffer[1024];
    size_t loaded = 0;

    printf("Enter key values from '%s':\n", filename);

    while (fgets(buffer, sizeof(buffer), f)) {
        char* key = trim(buffer);
        if (strlen(key) == 0) continue;

        printf("  Key '%s' -> value: ", key);
        fflush(stdout);

        char val_buf[256];
        if (!fgets(val_buf, sizeof(val_buf), stdin)) {
            fclose(f); return TABLE_NULL;
        }

        int value;
        if (sscanf(val_buf, "%d", &value) != 1) {
            fclose(f); return TABLE_NULL;
        }

        if (table_insert(table, key, value) != TABLE_OK) {
            fclose(f); return TABLE_ALLOC_FAILED;
        }
        loaded++;
    }

    fclose(f);
    return TABLE_OK;
}

size_t table_size(const Table* table) {
    return table ? table->data->len : 0;
}

bool table_is_sorted(const Table* table) {
    return table ? table->is_sorted : false;
}

void table_print(const Table* table) {
    if (!table || table->data->len == 0) {
        printf("(Segfault)\n");
        return;
    }

    printf("Table (%zu elements, %s)\n", table_size(table), table_is_sorted(table) ? "Sorted" : "Unsorted");
    for (size_t i = 0; i < table_size(table); i++) {
        Item item;
        get_vector_Item(table->data, i, &item);
        printf("%s -> %d\n", item.key, item.value);
    }
}

void table_clear(Table* table) {
    if (!table) return;
    destroy_vector_Item(table->data, true);
    table->data = init_vector_Item(2);
    table->is_sorted = false;
}

void table_destroy(Table* table) {
    if (!table) return;
    destroy_vector_Item(table->data, true);
    free(table);
}

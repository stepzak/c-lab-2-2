#include "../include/table.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>

#include "../include/bisort.h"
#include "../include/helpers.h"

Table* table_init(size_t initial_capacity) {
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


Vector_Item* table_find(Table* table, const char* key) {
    if (unlikely(!table || !key)) return NULL;
    Vector_Item* result = init_vector_Item(2);
    if (unlikely(!result)) return NULL;

    if (!table_is_sorted(table)) {
        fprintf(stderr, "table is not sorted, using linear search\n");
        for (size_t i = 0; i < table_size(table); i++) {
            Item* item;
            if (get_vector_pointer_Item(table->data, i, &item) == VECTOR_OK) {
                if (strcmp(item->key, key) == 0) {
                    if (push_vector_Item(result, *item) != VECTOR_OK) {
                        destroy_vector_Item(result, true);
                        return NULL;
                    }
                }
            }
        }

        return result->len > 0 ? result : (destroy_vector_Item(result, true), NULL);
    }
    char *key_ptr = (char *) key;
    Item* found = bsearch(&key_ptr, table->data->data,
                   table_size(table), sizeof(Item), item_compare_key);
    if (unlikely(!found)) {
        destroy_vector_Item(result, false);
        return NULL;
    }

    Item* left = found;
    while (left > table->data->data) {
        Item* prev = left - 1;
        if (strcmp(prev->key, key) != 0) break;
        left = prev;
    }

    Item* right = found;
    Item* end = table->data->data + table_size(table);
    while (right < end - 1) {
        Item* next = right + 1;
        if (strcmp(next->key, key) != 0) break;
        right = next;
    }

    for (Item* curr = left; curr <= right; curr++) {
        if (push_vector_Item(result, *curr) != VECTOR_OK) {
            destroy_vector_Item(result, true);
            return NULL;
        }
    }

    return result;
}

TableStatus table_sort(Table *table) {
    if (unlikely(!table)) return TABLE_NULL;
    if (table_is_sorted(table)) return TABLE_OK;
    bisort(table->data->data, table_size(table), sizeof(Item), item_compare_key);
    table->is_sorted = true;
    return TABLE_OK;
}

TableLoadFileResult table_load_from_file(Table *table, const char *filename) {
    if (unlikely(!table || !filename)) return (TableLoadFileResult) {.loaded = 0, .status = TABLE_NULL};
    FILE *file = fopen(filename, "r");
    if (unlikely(!file)) return (TableLoadFileResult) {.loaded = 0, .status = TABLE_NULL};

    char buffer[1024];
    char *key = NULL;
    size_t line_num = 0;
    TableLoadFileResult res = (TableLoadFileResult) {.status = TABLE_OK, .loaded = 0};
    while (fgets(buffer, sizeof(buffer), file)) {
        char *line = trim(buffer);
        if (strlen(line) == 0) continue;
        if (line_num == 0) {
            key = strdup(trim(line));
            if (!key) {
                res.status =  TABLE_ALLOC_FAILED;
                break;
            }
        } else {
            if (!key) {
                res.status = TABLE_NULL;
                break;
            }

            char* endptr;
            errno = 0;
            long val = strtol(line, &endptr, 10);
            if (errno != 0 || endptr == line || *endptr != '\0') {
                free(key);
                res.status = TABLE_NULL;
                break;
            }

            if (val < INT_MIN || val > INT_MAX) {
                free(key);
                res.status = TABLE_NULL;
                break;
            }

            if (table_insert(table, key, (int) val) != TABLE_OK) {
                free(key);
                res.status = TABLE_NOT_FOUND;
                break;
            }
            free(key);
            key = NULL;
            res.loaded += 1;
        }
        line_num = 1 - line_num;
    }

    if (res.status == TABLE_OK && key != NULL) {
        fprintf(stderr, "Error: key '%s' has no value\n", key);
        free(key);
        res.status = TABLE_NULL;
    }

    fclose(file);
    return res;
}


TableLoadFileResult table_load_keys_interactive(Table* table, const char* filename) {
    if (!table || !filename) return (TableLoadFileResult) {.loaded = 0, .status = TABLE_NULL};

    FILE* f = fopen(filename, "r");
    if (!f) return (TableLoadFileResult) {.loaded = 0, .status = TABLE_NULL};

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
            fclose(f); return (TableLoadFileResult) {.loaded = loaded, .status = TABLE_NULL};
        }

        int value;
        if (sscanf(val_buf, "%d", &value) != 1) {
            fclose(f); return (TableLoadFileResult) {.loaded = loaded, .status = TABLE_NULL};
        }

        if (table_insert(table, key, value) != TABLE_OK) {
            fclose(f); return (TableLoadFileResult) {.loaded = loaded, .status = TABLE_NULL};
        }
        loaded++;
    }

    fclose(f);
    return (TableLoadFileResult) {.loaded = loaded, .status = TABLE_OK};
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

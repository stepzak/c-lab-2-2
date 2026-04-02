
#ifndef ITEM_H
#define ITEM_H

typedef struct Item {
    char* key;
    int value;
} Item;

typedef enum ItemStatus {
    ITEM_OK,
    ITEM_NULL,
    ITEM_MALLOC_FAILED,
} ItemStatus;

void item_destroy(Item* item);
ItemStatus item_copy(Item* dest, const Item* src);

int item_compare(const void* a, const void* b);
int item_compare_key(const void* key_ptr, const void* item_ptr);

#endif //ITEM_H

#include <stdio.h>
#include <string.h>
#include "../include/table.h"
#include "../include/helpers.h"

void print_help() {
    printf("Usage:\n");
    printf("help - ...\n");
    printf("exit - ... \n");
    printf("load <file> - loads table(1st line: key, 2nd line: value, 3rd value: key, ...) from a file\n");
    printf("load-keys <file> - load keys from a file and enter their values interactively\n");
    printf("set <key> <value> - set key with value\n");
    printf("find <key> - find value by key\n");
    printf("sort - sort the table\n");
    printf("clear - clears the table\n");
    printf("print - print the table\n\n");
}

static void cmd_load(Table *table, const char *args) {
    if (!args || strlen(args) == 0) {
        printf("Usage: load <file>\n");
        return;
    }
    TableStatus res = table_load_from_file(table, args);
    if (res == TABLE_OK) {
        printf("Loaded %zu pairs from '%s'\n", table_size(table), args);
    } else {
        fprintf(stderr, "Err: error loading file, code: %d)\n", res);
    }
}

static void cmd_load_keys(Table *table, const char *args) {
    if (!args || strlen(args) == 0) {
        printf("Usage: load-keys <file>\n");
        return;
    }
    TableStatus res = table_load_keys_interactive(table, args);
    if (res == TABLE_OK) {
        printf("Loaded %zu pairs from '%s'\n", table_size(table), args);
    } else {
        fprintf(stderr, "Err: error loading file, code: %d)\n", res);
    }
}

static void cmd_set(Table* table, const char* args) {
    if (!args) {
        printf("Usage: set <key> <value>\n");
        return;
    }

    char* arg_copy = strdup(args);
    if (!arg_copy) {
        fprintf(stderr, "OOM\n");
        return;
    }

    char* key = trim(arg_copy);
    char* value_str = strchr(key, ' ');

    if (!value_str) {
        printf("Usage: set <key> <value>\n");
        free(arg_copy);
        return;
    }

    *value_str = '\0';
    value_str = trim(value_str + 1);

    int value = atoi(value_str);
    TableStatus res = table_upsert(table, key, value);

    if (res == TABLE_OK) {
        printf("Set: %s = %d\n", key, value);
    } else {
        fprintf(stderr, "Err: %d\n", res);
    }

    free(arg_copy);
}

static void cmd_find(const Table* table, const char* args) {
    if (!args || strlen(args) == 0) {
        printf("Usage: find <key>\n");
        return;
    }

    Item* result = table_find((Table*)table, args);

    if (result) {
        printf("%d\n", result->value);
    } else {
        printf("Segfault\n");
    }
}

static void cmd_sort(Table* table) {
    TableStatus res = table_sort(table);
    if (res == TABLE_OK) {
        printf("Sorted\n");
    } else {
        fprintf(stderr, "Err: %d)\n", res);
    }
}

static void cmd_print(const Table* table) {
    printf("\n");
    table_print(table);
    printf("\n");
}

static void cmd_clear(Table* table) {
    table_clear(table);
    printf("Cleared\n");
}

static int execute_command(Table* table, char* input) {
    char* cmd = trim(input);
    if (strlen(cmd) == 0) return 0;

    char* args = strchr(cmd, ' ');
    if (args) {
        *args = '\0';
        args = trim(args + 1);
    }

    if (strcmp(cmd, "help") == 0) {
        print_help();
        return 0;
    }

    if (strcmp(cmd, "load") == 0) {
        cmd_load(table, args);
        return 0;
    }

    if (strcmp(cmd, "load-keys") == 0) {
        cmd_load_keys(table, args);
        return 0;
    }

    if (strcmp(cmd, "set") == 0) {
        cmd_set(table, args);
        return 0;
    }

    if (strcmp(cmd, "find") == 0) {
        cmd_find(table, args);
        return 0;
    }

    if (strcmp(cmd, "sort") == 0) {
        cmd_sort(table);
        return 0;
    }

    if (strcmp(cmd, "print") == 0) {
        cmd_print(table);
        return 0;
    }

    if (strcmp(cmd, "clear") == 0) {
        cmd_clear(table);
        return 0;
    }

    if (strcmp(cmd, "exit") == 0) {
        return 1;
    }

    printf("Unknown cmd: '%s'. Enter 'help'\n", cmd);
    return 0;
}

int main(void) {
    Table* table = table_init(8);
    if (!table) {
        fprintf(stderr, "Are you running this on a potato?");
        return 1;
    }

    char buffer[4096];
    int exit_flag = 0;

    while (!exit_flag) {
        printf("> ");
        fflush(stdout);
        fflush(stderr);

        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("\n");
            break;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        exit_flag = execute_command(table, buffer);
    }
    table_destroy(table);
    return 0;
}

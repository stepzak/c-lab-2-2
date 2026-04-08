#include <errno.h>
#include <stdio.h>
#include <cli/cli.h>
#include "../include/table.h"
#define UNUSED(x) (void)(x)

void handle_help(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);
    printf("Example help command\n");
    for (size_t i = 0; i < app->cmds_count; i++) {
        cli_cmd_t cmd = app->cmds[i];
        printf("%s: \t%s", cmd.name, cmd.help);
        if (cmd.args_count != 0) {
            printf(". Usage: %s", cmd.name);
            for (size_t j = 0; j < app->cmds[i].args_count; j++) {
                char *arg_type;
                arg_type_t arg = cmd.args_spec[j];
                switch (arg) {
                    case CLI_TYPE_DOUBLE: arg_type = "double";
                        break;
                    case CLI_TYPE_INT: arg_type = "int";
                        break;
                    case CLI_TYPE_STRING: arg_type = "string";
                        break;
                    case CLI_TYPE_NONE: arg_type = "none(fot flags only)";
                        break;
                    default: arg_type = "unknown";
                        break;
                }
                printf(" <%s>", arg_type);
            }
        }
        printf("\n");
    }
}

void cmd_load(cli_app_t *app, cli_result_t *result) {
    Table *table = app->context;
    const char *args = result->pos_args[0].as.s;
    TableLoadFileResult res = table_load_from_file(table, args);
    if (res.status == TABLE_OK) {
        printf("Loaded %zu pairs from '%s'\n", res.loaded, args);
    } else {
        fprintf(stderr, "Err: error loading file, code: %d)\n", res.status);
    }
}

void cmd_load_keys(cli_app_t *app, cli_result_t *result) {
    Table *table = app->context;
    const char *args = result->pos_args[0].as.s;
    TableLoadFileResult res = table_load_keys_interactive(table, args);
    if (res.status == TABLE_OK) {
        printf("Loaded %zu pairs from '%s'\n", res.loaded, args);
    } else {
        fprintf(stderr, "Err: error loading file, code: %d)\n", res.status);
    }
}

void cmd_add(cli_app_t *app, cli_result_t *result) {
    Table *table = app->context;
    const char *key = result->pos_args[0].as.s;
    int value = result->pos_args[1].as.i32;
    TableStatus res = table_insert(table, key, value);

    if (res == TABLE_OK) {
        printf("Set: %s = %d\n", key, value);
    } else {
        fprintf(stderr, "Err: %d\n", res);
    }
}

void cmd_find(cli_app_t *app, cli_result_t *result) {
    Table *table = app->context;
    const char *args = result->pos_args[0].as.s;
    Vector_Item *result_vec = table_find(table, args);

    if (result_vec) {
        for (size_t i = 0; i < result_vec->len; i++) {
            Item item;
            get_vector_Item(result_vec, i, &item);
            printf("[%zu] %s -> %d\n", i + 1, item.key, item.value);
        }
        destroy_vector_Item(result_vec, false);
    } else {
        printf("Segfault\n");
    }
}

void cmd_sort(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);
    Table *table = app->context;
    TableStatus res = table_sort(table);
    if (res == TABLE_OK) {
        printf("Sorted\n");
    } else {
        fprintf(stderr, "Err: %d)\n", res);
    }
}

void cmd_print(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);

    Table *table = app->context;
    printf("\n");
    table_print(table);
    printf("\n");
}

void cmd_clear(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);

    Table *table = app->context;
    table_clear(table);
    printf("Cleared\n");
}

void exit_handler(cli_app_t *app, cli_result_t *result) {
    UNUSED(result);

    app->running = false;
}

static arg_type_t spec_one_str[] = {CLI_TYPE_STRING};
static arg_type_t spec_str_int[] = {CLI_TYPE_STRING, CLI_TYPE_INT};

static cli_cmd_t commands[] = {
    {.name = "help", .help = "Show this message", .handler = handle_help},
    {.name = "exit", .help = "Exit the program", .handler = exit_handler},
    {.name = "load", .help = "Load from file", .handler = cmd_load, .args_count = 1, .args_spec = spec_one_str},
    {
        .name = "load-keys", .help = "Load keys only", .handler = cmd_load_keys, .args_count = 1,
        .args_spec = spec_one_str
    },
    {.name = "add", .help = "Add key-value", .handler = cmd_add, .args_count = 2, .args_spec = spec_str_int},
    {.name = "find", .help = "Find by key", .handler = cmd_find, .args_count = 1, .args_spec = spec_one_str},
    {.name = "print", .help = "Print table", .handler = cmd_print},
    {.name = "clear", .help = "Clear table", .handler = cmd_clear},
    {.name = "sort", .help = "Sort table", .handler = cmd_sort},
};

int main(void) {
    Table *table = table_init(8);
    if (unlikely(!table)) {
        fprintf(stderr, "Are you running this on a potato?");
        return 1;
    }

    size_t argc = sizeof(commands) / sizeof(cli_cmd_t);

    printf("Type 'help'\n");
    cli_app_t *app = cli_app_init(table, commands, argc, NULL);
    if (unlikely(!app)) {
        fprintf(stderr, "Are you running this on a potato?");
        table_destroy(table);
        return 1;
    }
    cli_app_run(app);
    table_destroy(table);
    cli_app_destroy(app);
    return 0;
}

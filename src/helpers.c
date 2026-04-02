#include <ctype.h>
#include <stddef.h>
#include <string.h>

char* trim(char *str) {
    if (!str) return NULL;
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) str[--len] = '\0';
    while (isspace((unsigned char)*str)) str++;
    return str;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *concat(const char *a, const char *b) {
    size_t len = strlen(a) + strlen(b) + 1;
    char *result = malloc(len);
    if (!result) return NULL;

    strcpy(result, a);
    strcat(result, b);
    return result;
}

char *append(char *dst, const char *src) {
    size_t new_len = (dst ? strlen(dst) : 0) + strlen(src) + 1;
    char *result = realloc(dst, new_len);
    if (!result) return NULL;

    if (dst == NULL) result[0] = '\0'; // Ensure null-terminated on first call
    strcat(result, src);
    return result;
}
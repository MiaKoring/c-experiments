#include "array.h"
#include <stdlib.h>

#ifndef PROJ_1_DICTIONARY_H
#define PROJ_1_DICTIONARY_H

typedef struct Entry {
    char *key;
    DynamicValue value;
    struct Entry *next;
} Entry;

typedef struct Dictionary {
    Entry **buckets;
    size_t capacity;
    size_t count;
    DataType type;
} Dictionary;

void         dictionary_init(Dictionary *dict, size_t capacity, DataType type);
void         dictionary_set(Dictionary *dict, const char *key, void *value);
DynamicValue *dictionary_get(const Dictionary *dict, const char *key);
void         dictionary_remove(Dictionary *dict, const char *key);
void         dictionary_free(Dictionary *dict);
Array        dictionary_keys(Dictionary *dict);
Array        dictionary_values(Dictionary *dict);
char         *dictionary_string(Dictionary *dict);

#endif //PROJ_1_DICTIONARY_H

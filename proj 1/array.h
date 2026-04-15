#include <stdlib.h>
#ifndef PROJ_1_ARRAY_H
#define PROJ_1_ARRAY_H

typedef enum DataType {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING
} DataType;

typedef struct DynamicValue {
    DataType type;
    union {
        int i_val;
        float f_val;
        char *s_val;
    } data;
} DynamicValue;

typedef struct Array {
    size_t count;
    size_t capacity;
    DynamicValue *data;
    DataType type;
} Array;

void array_init(Array *a, size_t initial_capacity, DataType type);
int array_append(Array *self, void *value);
void array_free(Array *self);
void array_remove_index(Array *self, size_t index);
void array_print(Array *self);

#endif
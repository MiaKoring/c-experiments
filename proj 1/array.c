#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "array.h"
#include "strings.h"

void array_init(Array *a, size_t initial_capacity, const DataType type) {
    if (initial_capacity <= 0) initial_capacity = 1;
    a->data = calloc(initial_capacity, sizeof(DynamicValue));
    a->count = 0;
    a->capacity = initial_capacity;
    a->type = type;
}

int array_append(Array *self, void *value) {
    if (self->count == self->capacity) {
        // Double capacity
        self->capacity *= 2;
        // realloc handles copying the old data to the new location
        DynamicValue *tmp = realloc(self->data, self->capacity * sizeof(DynamicValue));
        if (tmp == NULL) {
            fprintf(stderr, "allocating more space on array failed\n");
            self->capacity /= 2; // roll back
            return 0;
        }
        self->data = tmp;
    }

    DynamicValue newValue;

    newValue.type = self->type;

    switch (self->type) {
        case TYPE_INT:
            newValue.data.i_val = *(int*) value;
            break;
        case TYPE_FLOAT:
            newValue.data.f_val = *(float*) value;
            break;
        case TYPE_STRING:
            newValue.data.s_val = strdup((char*)value);;
            break;
    }

    self->data[self->count] = newValue;
    self->count++;

    return 1;
}

void array_free(Array *self) {
    if (self->type == TYPE_STRING) {
        for (size_t i = 0; i < self->count; i++) {
            free(self->data[i].data.s_val);
        }
    }
    free(self->data);
    self->data = NULL;
    self->count = self->capacity = 0;
}

void array_remove_index(Array *self, const size_t index) {
    if (index >= self->count) return;

    if (self->type == TYPE_STRING && self->data[index].data.s_val != NULL) {
        free(self->data[index].data.s_val);
    }

    const size_t elements_to_move = self->count - index - 1;
    if (elements_to_move > 0) {
        memmove(&self->data[index], &self->data[index + 1], elements_to_move * sizeof(DynamicValue));
    }

    self->count--;
}

void array_print(Array *self) {
    char* s = NULL;

    for (size_t i = 0; i < self->count; i++) {
        const DynamicValue e = self->data[i];
        char buf[64];
        switch (self->data[i].type) {
            case TYPE_INT:
                snprintf(buf, sizeof(buf), "%d", e.data.i_val);
                s = append(s, buf);
                s = append(s, ", ");
                break;
            case TYPE_FLOAT:
                snprintf(buf, sizeof(buf), "%f", e.data.f_val);
                s = append(s, buf);
                s = append(s, ", ");
                break;
            case TYPE_STRING:
                s = append(s, e.data.s_val);
                s = append(s, ", ");
        }
    }

    printf("%s\n", s);
    free(s);
}
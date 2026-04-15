#include "dictionary.h"
#include "strings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void dictionary_init(Dictionary *dict, size_t capacity, DataType type) {
    if (capacity < 8) capacity = 8;

    dict->type = type;
    dict->capacity = capacity;

    // initialize memory with all 0
    dict->buckets = calloc(capacity, sizeof(Entry *));
    dict->count = 0;
}

unsigned long hash(const unsigned char *key) {
    unsigned long hash = 5381;
    int c;

    while ((c = *key++)) {
        // hash * 33 + c
        hash = ((hash << 5) + hash) + c;
    }

    return hash;
}

size_t key_hash(const size_t capacity, const char *key) {
    unsigned long hashval = hash((unsigned char*) key);

    return hashval % capacity;
}

__attribute__((malloc))
static Entry *entry_create(const char *key, const DynamicValue value) {
    // allocate memory for new Entry
    Entry *e = malloc(sizeof(Entry));
    // allocation failed
    if (!e) return NULL;

    // dupe key for ownership purposes
    e->key = strdup(key);
    if (!e->key) {
        free(e);
        return NULL;
    }

    e->value = value;
    e->next = NULL;
    return e;
}

static void entry_free(Entry *e, const DataType type) {
    free(e->key);
    if (type == TYPE_STRING) free(e->value.data.s_val);
    free(e);
}

static DynamicValue make_value(const DataType type, void *value) {
    DynamicValue v;
    v.type = type;
    switch (type) {
        case TYPE_INT:    v.data.i_val = *(int *)value;       break;
        case TYPE_FLOAT:  v.data.f_val = *(float *)value;     break;
        case TYPE_STRING: v.data.s_val = strdup((char *)value); break;
    }
    return v;
}

static void dictionary_rehash(Dictionary *dict) {
    size_t new_capacity = dict->capacity * 2;

    // allocates memory for new_capacity with all 0
    Entry **new_buckets = calloc(new_capacity, sizeof(Entry *));

    // allocation failed
    if (!new_buckets) {
        fprintf(stderr, "dictionary_rehash: out of memory\n");
        return;
    }

    // iterate over all old entries
    for (size_t i = 0; i < dict->capacity; i++) {
        // get current entry
        Entry *e = dict->buckets[i];

        // Execute once and continue while there is a next on the entry
        while (e) {
            // get next if exists
            Entry *next = e->next;
            // get index for key with new capacity
            size_t index = key_hash(new_capacity, e->key);
            // set next to the existing one in new bucked (if exists)
            e->next = new_buckets[index];
            // put the entry at the rehashed location
            new_buckets[index] = e;
            // continue with the previously saved next from the old capacity dictionary
            e = next;
        }
    }

    free(dict->buckets);

    // update the dictionary to use the increased size.
    dict->buckets = new_buckets;
    dict->capacity = new_capacity;
}

void dictionary_set(Dictionary *dict, const char *key, void *value) {
    // remove value
    if (value == NULL) {
        dictionary_remove(dict, key);
        return;
    }

    // make DynamicValue from type erased value
    const DynamicValue v = make_value(dict->type, value);

    // if capacity is already reached, rehash and increase capacity
    if (dict->count >= dict->capacity) dictionary_rehash(dict);

    // get target index through hashing
    const size_t hashval = key_hash(dict->capacity, key);

    Entry *existingEntry = dict->buckets[hashval];

    while (existingEntry) {
        if (strcmp(existingEntry->key, key) == 0) {
            if (dict->type == TYPE_STRING) free(existingEntry->value.data.s_val);
            existingEntry->value = v;
            return;
        }
        existingEntry = existingEntry->next;
    }

    Entry *e = entry_create(key, v);

    e->next = existingEntry;
    dict->buckets[hashval] = e;
    dict->count++;
}

DynamicValue *dictionary_get(const Dictionary *dict, const char *key) {
    // hash key to get index
    const size_t hashval = key_hash(dict->capacity, key);

    // get first entry at index
    Entry *e = dict->buckets[hashval];

    // get value for correct match (conflict resolution)
    while (e) {
        // stringcompare returns 0 when equal
        if (strcmp(e->key, key) == 0) {
            return &e->value;
        }
        // go to the next hash conflict for checking
        e = e->next;
    }

    return NULL;
}

void dictionary_remove(Dictionary *dict, const char *key) {
    // hash key to get index
    const size_t hashval = key_hash(dict->capacity, key);

    Entry* e = dict->buckets[hashval];
    Entry* p = NULL;

    while (e) {
        if (strcmp(e->key, key) == 0) {
            if (p) {
                p->next = e->next;
            } else {
                dict->buckets[hashval] = e->next;
            }

            entry_free(e, dict->type);
            dict->count--;
            return;
        }

        p = e;
        e = e->next;
    }
}

void dictionary_free(Dictionary *dict) {
    for (size_t i = 0; i < dict->capacity; i++) {
        Entry *e = dict->buckets[i];

        while (e) {
            Entry *next = e->next;
            entry_free(e, dict->type);
            e = next;
        }
    }
    free(dict->buckets);
}

Array dictionary_keys(Dictionary *dict) {
    Array keys;
    array_init(&keys, dict->count, TYPE_STRING);

    for (size_t i = 0; i < dict->capacity; i++) {
        Entry *e = dict->buckets[i];
        while (e) {
            array_append(&keys, e->key);
            e = e->next;
        }
    }

    return keys;
}

Array dictionary_values(Dictionary *dict) {
    Array values;
    array_init(&values, dict->count, dict->type);

    for (size_t i = 0; i < dict->capacity; i++) {
        Entry *e = dict->buckets[i];
        while (e) {
            switch (dict->type) {
                case TYPE_STRING:
                    array_append(&values, e->value.data.s_val);
                    break;
                case TYPE_INT:
                    array_append(&values, &e->value.data.i_val);
                    break;
                case TYPE_FLOAT:
                    array_append(&values, &e->value.data.f_val);
                    break;
            }
            e = e->next;
        }
    }

    return values;
}

char *dictionary_string(Dictionary *dict) {
    char *s = NULL;

    for (size_t i = 0; i < dict->capacity; i++) {
        Entry *e = dict->buckets[i];
        while (e) {
            s = append(s, e->key);
            s = append(s, ": ");

            char buf[64];
            switch (dict->type) {
                case TYPE_STRING:
                    s = append(s, e->value.data.s_val);
                    break;
                case TYPE_FLOAT:
                    snprintf(buf, sizeof(buf), "%f", e->value.data.f_val);
                    s = append(s, buf);
                    break;
                case TYPE_INT:
                    snprintf(buf, sizeof(buf), "%d", e->value.data.i_val);
                    s = append(s, buf);
                    break;
            }
            s = append(s, "\n");
            e = e->next;
        }
    }
    return s;
}
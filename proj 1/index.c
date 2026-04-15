#include <stdio.h>
#include <stdlib.h>
#include "array.h"
#include "dictionary.h"
#include <string.h>

void test_dictionary() {
    printf("running \n");
    Dictionary dict;
    dictionary_init(&dict, 8, TYPE_STRING);

    dictionary_set(&dict, "a", "Hi");
    dictionary_set(&dict, "b", "my");
    dictionary_set(&dict, "c", "name");
    dictionary_set(&dict, "d", "is");
    dictionary_set(&dict, "e", "Mia");
    dictionary_set(&dict, "f", ".");
    dictionary_set(&dict, "g", "What");
    dictionary_set(&dict, "h", "is");
    dictionary_set(&dict, "i", "your");
    dictionary_set(&dict, "j", "Name");
    dictionary_set(&dict, "k", "?");

    char *initial = dictionary_string(&dict);
    printf("%s\n", initial);
    free(initial);

    if (strcmp(dictionary_get(&dict, "a")->data.s_val, "Hi") == 0) {
        printf("Result for key a as expected\n");
    } else printf("Result for a does not match expectations\n");

    if (strcmp(dictionary_get(&dict, "i")->data.s_val, "your") == 0) {
        printf("Result for key i as expected\n");
    } else printf("Result for i does not match expectations\n");

    dictionary_set(&dict, "j", "Pet");

    if (strcmp(dictionary_get(&dict, "j")->data.s_val, "Pet") == 0) {
        printf("Result for key j as expected\n");
    } else printf("Result for j does not match expectations\n");

    dictionary_set(&dict, "k", NULL);
    if (dictionary_get(&dict, "k") == NULL) {
        printf("Result for key k is NULL as expected\n");
    } else printf("Result for k does not match expectations\n");

    char *str = dictionary_string(&dict);
    printf("%s\n", str);
    free(str);

    Array keys = dictionary_keys(&dict);
    array_print(&keys);
    array_free(&keys);

    Array values = dictionary_values(&dict);
    array_print(&values);
    array_free(&values);
}

void test_array() {
    Array array;
    array_init(&array, 2, TYPE_INT);

    int one = 11;
    int two = 22;
    int three = 33;
    array_append(&array, &one);
    array_append(&array, &two);
    array_append(&array, &three);

    for (int i = 0; i < array.count; i++) {
        printf("%d\n", array.data[i].data.i_val);
    }

    array_remove_index(&array, 1);

    printf("\n");

    for (int i = 0; i < array.count; i++) {
        printf("%d\n", array.data[i].data.i_val);
    }
}

int main(void) {
    test_dictionary();
}
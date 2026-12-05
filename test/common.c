#include "common.h"

int compare_int_data(void* left, void* right) {
    int a = *(int*)left;
    int b = *(int*)right;
    return (a > b) - (a < b);
}

int compare_null_as_zero(void* left, void* right) {
    int a = left == NULL ? 0 : *(int*)left;
    int b = right == NULL ? 0 : *(int*)right;
    return (a > b) - (a < b);
}

int list_matches_values(t_list* list, const int* values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (list == NULL || list->data == NULL || *(int*)list->data != values[i]) return 0;
        list = list->next;
    }
    return list == NULL;
}

int list_contains_exact_nodes(t_list* list, t_list* const* nodes, size_t count) {
    size_t seen = 0;
    while (list != NULL) {
        size_t i = 0;
        while (i < count && list != nodes[i]) i++;
        if (i == count || (seen & ((size_t)1 << i))) return 0;
        seen |= (size_t)1 << i;
        list = list->next;
    }
    return seen == (((size_t)1 << count) - 1);
}

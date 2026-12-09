#ifndef LIBASM_TEST_COMMON_H
#define LIBASM_TEST_COMMON_H

#include <stddef.h>
#include "libasm_bonus.h"

int compare_int_data(void* left, void* right);
int compare_null_as_zero(void* left, void* right);
int list_matches_values(t_list* list, const int* values, size_t count);
int list_contains_exact_nodes(t_list* list, t_list* const* nodes, size_t count);

#endif

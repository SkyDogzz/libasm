#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests_bonus.h"
#include "common.h"

static int run_sort_case(const char* label, const int* input, const int* expected, size_t count, int sort_twice) {
    t_list nodes[8];
    t_list* original_nodes[8];
    for (size_t i = 0; i < count; i++) {
        nodes[i].data = (void*)&input[i];
        nodes[i].next = i + 1 < count ? &nodes[i + 1] : NULL;
        original_nodes[i] = &nodes[i];
    }

    t_list* head = count ? &nodes[0] : NULL;
    ft_list_sort(&head, compare_int_data);
    int passed = list_matches_values(head, expected, count) && list_contains_exact_nodes(head, original_nodes, count);
    if (passed && sort_twice) {
        ft_list_sort(&head, compare_int_data);
        passed = list_matches_values(head, expected, count) && list_contains_exact_nodes(head, original_nodes, count);
    }

    printf("%s" BOLD "[%s] " RESET "| %s\n", passed ? GREEN : RED, passed ? "OK" : "KO", label);
    return passed;
}

size_t run_ft_list_sort(void) {
    size_t errors = 0;

    t_list* empty = NULL;
    ft_list_sort(&empty, compare_int_data);
    if (empty == NULL)
        printf(GREEN BOLD "[OK] " RESET "| sort empty list\n");
    else {
        printf(RED BOLD "[KO] " RESET "| sort empty list\n");
        errors++;
    }

    t_list* null_cmp_head = NULL;
    ft_list_sort(NULL, compare_int_data);
    ft_list_sort(&null_cmp_head, NULL);
    if (null_cmp_head == NULL)
        printf(GREEN BOLD "[OK] " RESET "| null begin_list and null comparator handled\n");
    else {
        printf(RED BOLD "[KO] " RESET "| null begin_list and null comparator handled\n");
        errors++;
    }

    int single_value = 7;
    t_list single = {&single_value, NULL};
    t_list* single_head = &single;
    ft_list_sort(&single_head, compare_int_data);
    if (single_head == &single && list_matches_values(single_head, &single_value, 1))
        printf(GREEN BOLD "[OK] " RESET "| sort single-node list\n");
    else {
        printf(RED BOLD "[KO] " RESET "| sort single-node list\n");
        errors++;
    }

    const int mixed[] = {4, 1, 3, 1, 2};
    const int mixed_sorted[] = {1, 1, 2, 3, 4};
    const int ordered[] = {-3, 0, 5, 12};
    const int reversed[] = {12, 5, 0, -3};
    const int equal[] = {6, 6, 6, 6};
    const int signed_values[] = {8, -4, 0, -12, 3};
    const int signed_sorted[] = {-12, -4, 0, 3, 8};
    const int pair_desc[] = {9, -2};
    const int pair_asc[] = {-2, 9};

    if (!run_sort_case("sort mixed values with duplicates", mixed, mixed_sorted, 5, 0)) errors++;
    if (!run_sort_case("sort already sorted list", ordered, ordered, 4, 0)) errors++;
    if (!run_sort_case("sort reverse-sorted list", reversed, ordered, 4, 0)) errors++;
    if (!run_sort_case("sort two nodes in descending order", pair_desc, pair_asc, 2, 0)) errors++;
    if (!run_sort_case("sort two nodes in ascending order", pair_asc, pair_asc, 2, 0)) errors++;
    if (!run_sort_case("sort list with equal values", equal, equal, 4, 0)) errors++;
    if (!run_sort_case("sort mixed negative and positive values", signed_values, signed_sorted, 5, 0)) errors++;
    if (!run_sort_case("sort list twice", mixed, mixed_sorted, 5, 1)) errors++;

    const int extremes[] = {INT_MIN, 0, INT_MAX, -1, 1};
    const int extremes_sorted[] = {INT_MIN, -1, 0, 1, INT_MAX};
    if (!run_sort_case("sort integer extremes", extremes, extremes_sorted, 5, 0)) errors++;

    if (errors)
        printf(RED "%zu errors in ft_list_sort\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_sort\n" RESET);
    return errors;
}

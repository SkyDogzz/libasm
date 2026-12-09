#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests_bonus.h"

size_t run_ft_list_size(void) {
    int values[] = {10, 20, 30};
    t_list nodes[3] = {{&values[0], &nodes[1]}, {&values[1], &nodes[2]}, {&values[2], NULL}};
    size_t errors = 0;
    const unsigned int expected[] = {0, 1, 2, 3};
    t_list* heads[] = {NULL, &nodes[2], &nodes[1], &nodes[0]};

    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); i++) {
        unsigned int actual = ft_list_size(heads[i]);
        if (actual == expected[i])
            printf(GREEN BOLD "[OK] " RESET "| list size: expected %u, got %u\n", expected[i], actual);
        else {
            printf(RED BOLD "[KO] " RESET "| list size: expected %u, got %u\n", expected[i], actual);
            errors++;
        }
    }
    t_list long_nodes[128];
    for (size_t i = 0; i < 128; i++) {
        long_nodes[i].data = NULL;
        long_nodes[i].next = i + 1 < 128 ? &long_nodes[i + 1] : NULL;
    }
    if (ft_list_size(long_nodes) == 128)
        printf(GREEN BOLD "[OK] " RESET "| count 128 nodes, including null data\n");
    else {
        printf(RED BOLD "[KO] " RESET "| count 128 nodes, including null data\n");
        errors++;
    }

    if (errors)
        printf(RED "%zu errors in ft_list_size\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_size\n" RESET);
    return errors;
}

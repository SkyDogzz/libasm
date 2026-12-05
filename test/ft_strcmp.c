#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests.h"

size_t run_ft_strcmp(void) {
    const char* pairs[][2] = {{"", ""},
                              {"hello", "hello"},
                              {"hello", "hell"},
                              {"hell", "hello"},
                              {"abc", "abd"},
                              {"abd", "abc"},
                              {"space here", "space here"},
                              {"tab\there", "tab\there"},
                              {"line\none", "line\ntwo"},
                              {"!@#$", "!@%$"},
                              {"A", "a"},
                              {"", "x"},
                              {"x", ""},
                              {NULL, NULL}};
    size_t i = 0, errors = 0;

    while (pairs[i][0]) {
        int expected = strcmp(pairs[i][0], pairs[i][1]);
        int actual = ft_strcmp(pairs[i][0], pairs[i][1]);
        int expected_sign = (expected > 0) - (expected < 0);
        int actual_sign = (actual > 0) - (actual < 0);

        if (expected_sign == actual_sign) {
            printf(GREEN BOLD "[OK] " RESET "| '%s' vs '%s' | sign: %2d\n", pairs[i][0], pairs[i][1], actual_sign);
        } else {
            printf(RED BOLD "[KO] " RESET "| '%s' vs '%s' | libc: %2d | ft: %2d\n", pairs[i][0], pairs[i][1],
                   expected_sign, actual_sign);
            errors++;
        }
        i++;
    }
    const char high_a[] = {(char)0x80, '\0'};
    const char high_b[] = {(char)0xff, '\0'};
    if (((ft_strcmp(high_a, high_b) > 0) - (ft_strcmp(high_a, high_b) < 0)) !=
        ((strcmp(high_a, high_b) > 0) - (strcmp(high_a, high_b) < 0))) {
        printf(RED BOLD "[KO] " RESET "| high-bit bytes compare unsigned\n");
        errors++;
    } else
        printf(GREEN BOLD "[OK] " RESET "| high-bit bytes compare unsigned\n");
    if (errors)
        printf(RED "%zu errors in ft_strcmp\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strcmp\n" RESET);
    return errors;
}

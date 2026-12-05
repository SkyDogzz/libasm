#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests.h"

size_t run_ft_strdup(void) {
    const char* strs[] = {"",
                          "hello",
                          "Libasm",
                          "Assembly yourself!",
                          "leading and trailing spaces  ",
                          "\ttab\tseparated\ttext",
                          "line one\nline two",
                          "!@#$%^&*()_+-=[]{};':,./<>?",
                          NULL};
    size_t i = 0, errors = 0;

    while (strs[i]) {
        char* expected = strdup(strs[i]);
        char* actual = ft_strdup(strs[i]);

        if (expected == NULL || actual == NULL) {
            printf(RED BOLD "[KO] " RESET "| allocation failed for input '%s'\n", strs[i]);
            errors++;
        } else if (strcmp(expected, actual) == 0 && actual != strs[i]) {
            printf(GREEN BOLD "[OK] " RESET "| %-22s | duplicate matches\n", strs[i][0] ? strs[i] : "(empty)");
        } else {
            printf(RED BOLD "[KO] " RESET "| %-22s | expected: '%s', got: '%s'\n", strs[i][0] ? strs[i] : "(empty)",
                   expected, actual);
            errors++;
        }
        free(expected);
        free(actual);
        i++;
    }
    char long_src[4097];
    memset(long_src, 'z', sizeof(long_src) - 1);
    long_src[sizeof(long_src) - 1] = '\0';
    char* long_copy = ft_strdup(long_src);
    if (long_copy == NULL || long_copy == long_src || memcmp(long_copy, long_src, sizeof(long_src)) != 0) {
        printf(RED BOLD "[KO] " RESET "| 4096-byte duplicate\n");
        errors++;
    } else
        printf(GREEN BOLD "[OK] " RESET "| 4096-byte duplicate\n");
    free(long_copy);
    if (errors)
        printf(RED "%zu errors in ft_strdup\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strdup\n" RESET);
    return errors;
}

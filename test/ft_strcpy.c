#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests.h"

size_t run_ft_strcpy(void) {
    const char* strs[] = {"",
                          "hello",
                          "Libasm",
                          "Assembly yourself!",
                          "leading and trailing spaces  ",
                          "\ttab\tseparated\ttext",
                          "line one\nline two",
                          "\r\n",
                          "!@#$%^&*()_+-=[]{};':,./<>?",
                          "spaces   tabs\t and newline\n",
                          NULL};
    size_t i = 0, errors = 0;

    while (strs[i]) {
        char expected[128];
        char actual[128];

        strcpy(expected, strs[i]);
        ft_strcpy(actual, strs[i]);
        if (strcmp(expected, actual) == 0) {
            printf(GREEN BOLD "[OK] " RESET "| %-22s | copy matches\n", strs[i][0] ? strs[i] : "(empty)");
        } else {
            printf(RED BOLD "[KO] " RESET "| %-22s | expected: '%s', got: '%s'\n", strs[i][0] ? strs[i] : "(empty)",
                   expected, actual);
            errors++;
        }
        i++;
    }
    char long_src[4097], long_dst[4097];
    memset(long_src, 'q', sizeof(long_src) - 1);
    long_src[sizeof(long_src) - 1] = '\0';
    if (ft_strcpy(long_dst, long_src) != long_dst || memcmp(long_dst, long_src, sizeof(long_src)) != 0) {
        printf(RED BOLD "[KO] " RESET "| 4096-byte string copy\n");
        errors++;
    } else
        printf(GREEN BOLD "[OK] " RESET "| 4096-byte string copy\n");
    if (errors)
        printf(RED "%zu errors in ft_strcpy\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strcpy\n" RESET);
    return errors;
}

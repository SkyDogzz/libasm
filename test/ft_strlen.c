#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests.h"

size_t run_ft_strlen(void) {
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

    int i = 0;
    size_t res[2], errors = 0;

    while (strs[i]) {
        res[0] = strlen(strs[i]);
        res[1] = ft_strlen(strs[i]);
        if (res[0] == res[1]) {
            printf(GREEN BOLD "[OK] " RESET "| %-22s | libc: %3zu | ft: %3zu\n", strs[i][0] ? strs[i] : "(empty)",
                   res[0], res[1]);
        } else {
            printf(RED BOLD "[KO] " RESET "| %-22s | libc: %3zu | ft: %3zu\n", strs[i][0] ? strs[i] : "(empty)", res[0],
                   res[1]);
            errors++;
        }
        i++;
    }
    char long_str[4097];
    memset(long_str, 'x', sizeof(long_str) - 1);
    long_str[sizeof(long_str) - 1] = '\0';
    if (ft_strlen(long_str) != sizeof(long_str) - 1) {
        printf(RED BOLD "[KO] " RESET "| 4096-byte string length\n");
        errors++;
    } else
        printf(GREEN BOLD "[OK] " RESET "| 4096-byte string length\n");
    if (errors)
        printf(RED "%zu errors in ft_strlen\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strlen\n" RESET);
    return errors;
}

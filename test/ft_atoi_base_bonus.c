#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests_bonus.h"

size_t run_ft_atoi_base(void) {
    struct s_atoi_case {
        const char* str;
        const char* base;
        int expected;
    } cases[] = {{"0", "01", 0},
                 {"1", "01", 1},
                 {"101", "01", 5},
                 {"42", "0123456789", 42},
                 {"2A", "0123456789ABCDEF", 42},
                 {"-2A", "0123456789ABCDEF", -42},
                 {"+2A", "0123456789ABCDEF", 42},
                 {"  \t-2Axyz", "0123456789ABCDEF", -42},
                 {"--2A", "0123456789ABCDEF", 0},
                 {"2G", "0123456789ABCDEF", 2},
                 {"", "0123456789", 0},
                 {"123", "", 0},
                 {"123", "0", 0},
                 {"123", "001", 0},
                 {"123", "01+", 0},
                 {"123", "01-", 0},
                 {"123", "01 ", 0},
                 {"123", "01\t", 0},
                 {"123", "01\n", 0},
                 {"\v\f\r 101", "01", 5},
                 {"\t\n+101tail", "01", 5},
                 {"-0", "0123456789", 0},
                 {"-+-+-1", "01", 0},
                 {"  +", "0123456789", 0},
                 {"1111111111", "01", 1023},
                 {"7fffffff", "0123456789abcdef", 2147483647},
                 {"-80000000", "0123456789abcdef", (int)0x80000000u},
                 {"z", "0123456789abcdef", 0},
                 {"12\177", "0123456789", 12},
                 {"1", "0\177", 0},
                 {NULL, NULL, 0}};
    size_t i = 0, errors = 0;

    while (cases[i].str != NULL) {
        int actual = ft_atoi_base((char*)cases[i].str, (char*)cases[i].base);
        if (actual == cases[i].expected) {
            printf(GREEN BOLD "[OK] " RESET "| '%s' base '%s' | result: %d\n", cases[i].str, cases[i].base, actual);
        } else {
            printf(RED BOLD "[KO] " RESET "| '%s' base '%s' | expected: %d | got: %d\n", cases[i].str, cases[i].base,
                   cases[i].expected, actual);
            errors++;
        }
        i++;
    }
    if (errors)
        printf(RED "%zu errors in ft_atoi_base\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_atoi_base\n" RESET);
    return errors;
}

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "libasm.h"

void run_ft_strlen() {
    const char* strs[] = {
        "",
        "hello",
        "Libasm",
        "Assembly yourself!",
        "leading and trailing spaces  ",
        "\ttab\tseparated\ttext",
        "line one\nline two",
        "\r\n",
        "!@#$%^&*()_+-=[]{};':,./<>?",
        "spaces   tabs\t and newline\n",
        NULL
    };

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
    if (errors)
        printf(RED "%zu errors in ft_strlen\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strlen\n" RESET);
}

void run_ft_strcpy() {
    const char* strs[] = {
        "",
        "hello",
        "Libasm",
        "Assembly yourself!",
        "leading and trailing spaces  ",
        "\ttab\tseparated\ttext",
        "line one\nline two",
        "\r\n",
        "!@#$%^&*()_+-=[]{};':,./<>?",
        "spaces   tabs\t and newline\n",
        NULL
    };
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
    if (errors)
        printf(RED "%zu errors in ft_strcpy\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strcpy\n" RESET);
}

void run_ft_strcmp() {
    const char* pairs[][2] = {
        {"", ""},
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
        {NULL, NULL}
    };
    size_t i = 0, errors = 0;

    while (pairs[i][0]) {
        int expected = strcmp(pairs[i][0], pairs[i][1]);
        int actual = ft_strcmp(pairs[i][0], pairs[i][1]);
        int expected_sign = (expected > 0) - (expected < 0);
        int actual_sign = (actual > 0) - (actual < 0);

        if (expected_sign == actual_sign) {
            printf(GREEN BOLD "[OK] " RESET "| '%s' vs '%s' | sign: %2d\n",
                pairs[i][0], pairs[i][1], actual_sign);
        } else {
            printf(RED BOLD "[KO] " RESET "| '%s' vs '%s' | libc: %2d | ft: %2d\n",
                pairs[i][0], pairs[i][1], expected_sign, actual_sign);
            errors++;
        }
        i++;
    }
    if (errors)
        printf(RED "%zu errors in ft_strcmp\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strcmp\n" RESET);
}

void run_all_tests() {
    printf(BOLD "\nft_strlen\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-22s | %7s | %7s\n", "Input", "strlen", "ft_strlen");
    printf("------------------------------------------------------\n");
    run_ft_strlen();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_strcpy\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-22s | %s\n", "Input", "Result");
    printf("------------------------------------------------------\n");
    run_ft_strcpy();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_strcmp\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-18s | %-18s | %s\n", "String 1", "String 2", "Result");
    printf("------------------------------------------------------\n");
    run_ft_strcmp();
    printf("------------------------------------------------------\n\n");
}

int main(int argc, char** argv) {
    run_all_tests();
    return 0;
    (void)argc;
    (void)argv;
}

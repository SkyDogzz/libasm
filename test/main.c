#include <stdio.h>

#include "tests.h"
#ifdef BONUS_TESTS
#include "tests_bonus.h"
#endif

static size_t run_all_tests(void) {
    size_t errors = 0;
    printf(BOLD "\nft_strlen\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-22s | %7s | %7s\n", "Input", "strlen", "ft_strlen");
    printf("------------------------------------------------------\n");
    errors += run_ft_strlen();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_strcpy\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-22s | %s\n", "Input", "Result");
    printf("------------------------------------------------------\n");
    errors += run_ft_strcpy();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_strdup\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-22s | %s\n", "Input", "Result");
    printf("------------------------------------------------------\n");
    errors += run_ft_strdup();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_strcmp\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-18s | %-18s | %s\n", "String 1", "String 2", "Result");
    printf("------------------------------------------------------\n");
    errors += run_ft_strcmp();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_write\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_write();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_read\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_read();
    printf("------------------------------------------------------\n\n");

#ifdef BONUS_TESTS
    printf(BOLD "ft_atoi_base\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_atoi_base();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_push_front\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_list_push_front();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_size\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_list_size();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_sort\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_list_sort();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_remove_if\n" RESET);
    printf("------------------------------------------------------\n");
    errors += run_ft_list_remove_if();
    printf("------------------------------------------------------\n\n");
#endif
    return errors;
}

int main(void) {
    return run_all_tests() != 0;
}

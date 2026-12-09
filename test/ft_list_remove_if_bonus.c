#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests_bonus.h"
#include "common.h"

static size_t remove_if_free_calls;
static size_t remove_if_cmp_calls;

static void record_remove_if_free(void* data) {
    (void)data;
    remove_if_free_calls++;
}

static void free_remove_if_data(void* data) {
    free(data);
    remove_if_free_calls++;
}

static int record_compare_int_data(void* left, void* right) {
    remove_if_cmp_calls++;
    return compare_int_data(left, right);
}

static void record_remove_if_noop(void* data) {
    (void)data;
    remove_if_free_calls++;
}

static t_list* make_heap_list(const int* values, size_t count) {
    t_list* head = NULL;
    t_list** tail = &head;

    for (size_t i = 0; i < count; i++) {
        t_list* node = malloc(sizeof(*node));
        if (node == NULL) {
            while (head != NULL) {
                t_list* next = head->next;
                free(head);
                head = next;
            }
            return NULL;
        }
        int* data = malloc(sizeof(*data));
        if (data == NULL) {
            free(node);
            while (head != NULL) {
                t_list* next = head->next;
                free(head->data);
                free(head);
                head = next;
            }
            return NULL;
        }
        *data = values[i];
        node->data = data;
        node->next = NULL;
        *tail = node;
        tail = &node->next;
    }
    return head;
}

static int run_remove_if_case(const char* label, const int* input, size_t input_count, int target, const int* expected,
                              size_t expected_count, size_t expected_free_calls) {
    t_list* head = make_heap_list(input, input_count);
    if (input_count != 0 && head == NULL) {
        printf(RED BOLD "[KO] " RESET "| %s | allocation failed\n", label);
        return 0;
    }

    remove_if_free_calls = 0;
    remove_if_cmp_calls = 0;
    ft_list_remove_if(&head, &target, record_compare_int_data, free_remove_if_data);
    int passed = list_matches_values(head, expected, expected_count) && remove_if_free_calls == expected_free_calls;

    while (head != NULL) {
        t_list* next = head->next;
        free(head->data);
        free(head);
        head = next;
    }

    printf("%s" BOLD "[%s] " RESET "| %s\n", passed ? GREEN : RED, passed ? "OK" : "KO", label);
    return passed;
}

size_t run_ft_list_remove_if(void) {
    size_t errors = 0;

    t_list* empty = NULL;
    int target = 2;

    pid_t child = fork();
    if (child == -1) {
        printf(RED BOLD "[KO] " RESET "| null begin_list | fork failed\n");
        errors++;
    } else if (child == 0) {
        ft_list_remove_if(NULL, &target, compare_int_data, record_remove_if_free);
        _exit(0);
    } else {
        int status;
        if (waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == 0)
            printf(GREEN BOLD "[OK] " RESET "| null begin_list handled safely\n");
        else {
            printf(RED BOLD "[KO] " RESET "| null begin_list handled safely\n");
            errors++;
        }
    }

    remove_if_free_calls = 0;
    ft_list_remove_if(&empty, &target, compare_int_data, record_remove_if_free);
    if (empty == NULL && remove_if_free_calls == 0)
        printf(GREEN BOLD "[OK] " RESET "| remove from empty list\n");
    else {
        printf(RED BOLD "[KO] " RESET "| remove from empty list\n");
        errors++;
    }

    if (!run_remove_if_case("empty input stays empty", NULL, 0, target, NULL, 0, 0)) errors++;

    const int values[] = {2, 1, 3, 4};
    const int expected_remove_head[] = {1, 3, 4};
    const int expected_remove_middle[] = {2, 3, 4};
    const int expected_remove_tail[] = {2, 1, 3};
    const int expected_remove_all[] = {1, 3, 4};
    const int duplicates[] = {2, 1, 3, 2, 4, 2};

    if (!run_remove_if_case("no matching value leaves list unchanged", values, 4, 9, values, 4, 0)) errors++;
    if (!run_remove_if_case("remove matching head", values, 4, 2, expected_remove_head, 3, 1)) errors++;
    if (!run_remove_if_case("remove matching middle", values, 4, 1, expected_remove_middle, 3, 1)) errors++;
    if (!run_remove_if_case("remove matching tail", values, 4, 4, expected_remove_tail, 3, 1)) errors++;
    if (!run_remove_if_case("remove all duplicate matches", duplicates, 6, 2, expected_remove_all, 3, 3)) errors++;

    const int all_matches[] = {7, 7, 7};
    if (!run_remove_if_case("remove every node and leave empty head", all_matches, 3, 7, NULL, 0, 3)) errors++;
    int null_data_value = 0;
    t_list* null_data_head = malloc(sizeof(*null_data_head));
    if (null_data_head != NULL) {
        null_data_head->data = NULL;
        null_data_head->next = NULL;
    }
    remove_if_free_calls = 0;
    if (null_data_head != NULL)
        ft_list_remove_if(&null_data_head, &null_data_value, compare_null_as_zero, record_remove_if_noop);
    if (null_data_head == NULL && remove_if_free_calls == 1)
        printf(GREEN BOLD "[OK] " RESET "| comparator can match null data\n");
    else {
        printf(RED BOLD "[KO] " RESET "| comparator can match null data\n");
        errors++;
    }

    const int keep_values[] = {1, 2, 1};
    int* keep_data[3];
    for (size_t i = 0; i < 3; i++) {
        keep_data[i] = malloc(sizeof(*keep_data[i]));
        *keep_data[i] = keep_values[i];
    }
    t_list keep_nodes[3] = {{keep_data[0], &keep_nodes[1]}, {keep_data[1], &keep_nodes[2]}, {keep_data[2], NULL}};
    t_list* keep_head = &keep_nodes[0];
    ft_list_remove_if(&keep_head, (void*)&keep_values[2], compare_int_data, NULL);
    if (keep_head == &keep_nodes[0] && keep_head->next == &keep_nodes[1] && keep_head->next->next == &keep_nodes[2])
        printf(GREEN BOLD "[OK] " RESET "| null free callback leaves nodes unchanged\n");
    else {
        printf(RED BOLD "[KO] " RESET "| null free callback leaves nodes unchanged\n");
        errors++;
    }
    for (size_t i = 0; i < 3; i++) free(keep_data[i]);

    if (errors)
        printf(RED "%zu errors in ft_list_remove_if\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_remove_if\n" RESET);
    return errors;
}

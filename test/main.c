#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "libasm.h"

// void ft_list_sort(t_list** begin_list, int (*cmp)(void*, void*)) {
//     t_list** previous;
//     t_list* actual;
//     t_list* next;
//     int changed;
//
//     if (!begin_list || !*begin_list || !cmp) return;
//
//     do {
//         previous = begin_list;
//         actual = *begin_list;
//         changed = 0;
//
//         while (actual->next) {
//             next = actual->next;
//
//             if (cmp(actual->data, next->data) > 0) {
//                 actual->next = next->next;
//                 next->next = actual;
//                 *previous = next;
//
//                 previous = &next->next;
//                 changed = 1;
//             } else {
//                 previous = &actual->next;
//                 actual = next;
//             }
//         }
//     } while (changed);
// }

// void ft_list_remove_if(t_list** begin_list, void* data_ref, int (*cmp)(void* data, void* data_ref),
//                        void (*free_fct)(void* data)) {
//     if (begin_list == NULL || cmp == NULL || free_fct == NULL) return;
//
//     t_list** link = begin_list;
//     while (*link != NULL) {
//         t_list* node = *link;
//         if (cmp(node->data, data_ref) == 0) {
//             *link = node->next;
//             free_fct(node->data);
//             free(node);
//         } else {
//             link = &node->next;
//         }
//     }
// }

void run_ft_strlen() {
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
    if (errors)
        printf(RED "%zu errors in ft_strlen\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strlen\n" RESET);
}

void run_ft_strcpy() {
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
    if (errors)
        printf(RED "%zu errors in ft_strcpy\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strcpy\n" RESET);
}

void run_ft_strdup() {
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
    if (errors)
        printf(RED "%zu errors in ft_strdup\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strdup\n" RESET);
}

void run_ft_strcmp() {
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
    if (errors)
        printf(RED "%zu errors in ft_strcmp\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_strcmp\n" RESET);
}

void run_ft_write() {
    const char message[] = "ft_write through a pipe\n";
    char buffer[sizeof(message)];
    int pipefd[2];
    size_t errors = 0;
    ssize_t actual;
    int actual_errno;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }
    errno = EDOM;
    actual = ft_write(pipefd[1], message, sizeof(message) - 1);
    actual_errno = errno;
    close(pipefd[1]);
    ssize_t bytes_read = read(pipefd[0], buffer, sizeof(buffer) - 1);
    close(pipefd[0]);
    if (bytes_read >= 0) buffer[bytes_read] = '\0';

    if (actual == (ssize_t)(sizeof(message) - 1) && bytes_read == actual && strcmp(buffer, message) == 0 &&
        actual_errno == EDOM) {
        printf(GREEN BOLD "[OK] " RESET "| pipe write | return: %zd | errno unchanged\n", actual);
    } else {
        printf(RED BOLD "[KO] " RESET "| pipe write | return: %zd | bytes: %zd | errno: %d\n", actual, bytes_read,
               actual_errno);
        errors++;
    }

    errno = 0;
    ssize_t libc_result = write(-1, message, sizeof(message) - 1);
    int libc_errno = errno;
    errno = 0;
    actual = ft_write(-1, message, sizeof(message) - 1);
    actual_errno = errno;
    if (libc_result == -1 && actual == -1 && actual_errno == libc_errno) {
        printf(GREEN BOLD "[OK] " RESET "| invalid fd | return: %zd | errno: %d\n", actual, actual_errno);
    } else {
        printf(RED BOLD "[KO] " RESET "| invalid fd | libc: %zd/%d | ft: %zd/%d\n", libc_result, libc_errno, actual,
               actual_errno);
        errors++;
    }

    if (pipe(pipefd) == -1) {
        perror("pipe");
        errors++;
    } else {
        errno = EDOM;
        actual = ft_write(pipefd[1], message, 0);
        actual_errno = errno;
        close(pipefd[1]);
        close(pipefd[0]);
        if (actual == 0 && actual_errno == EDOM) {
            printf(GREEN BOLD "[OK] " RESET "| zero-byte write | return: 0 | errno unchanged\n");
        } else {
            printf(RED BOLD "[KO] " RESET "| zero-byte write | return: %zd | errno: %d\n", actual, actual_errno);
            errors++;
        }
    }

    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        errors++;
    } else if (child == 0) {
        errno = 0;
        (void)ft_write(STDOUT_FILENO, (const void*)1, 1);
        _exit(errno == EFAULT ? 0 : 1);
    } else {
        int status;
        if (waitpid(child, &status, 0) == -1) {
            perror("waitpid");
            errors++;
        } else if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            printf(GREEN BOLD "[OK] " RESET "| invalid buffer | errno: EFAULT\n");
        } else {
            printf(RED BOLD "[KO] " RESET "| invalid buffer | child status: 0x%x\n", status);
            errors++;
        }
    }

    if (errors)
        printf(RED "%zu errors in ft_write\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_write\n" RESET);
}

void run_ft_read() {
    const char message[] = "ft_read through a pipe\n";
    char buffer[sizeof(message)];
    int pipefd[2];
    size_t errors = 0;
    ssize_t actual;
    int actual_errno;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }
    if (write(pipefd[1], message, sizeof(message) - 1) != (ssize_t)(sizeof(message) - 1)) {
        perror("write to pipe");
        close(pipefd[0]);
        close(pipefd[1]);
        return;
    }
    close(pipefd[1]);
    memset(buffer, 0, sizeof(buffer));
    errno = EDOM;
    actual = ft_read(pipefd[0], buffer, sizeof(message) - 1);
    actual_errno = errno;
    close(pipefd[0]);
    if (actual == (ssize_t)(sizeof(message) - 1) && strcmp(buffer, message) == 0 && actual_errno == EDOM) {
        printf(GREEN BOLD "[OK] " RESET "| pipe read | return: %zd | content matches | errno unchanged\n", actual);
    } else {
        printf(RED BOLD "[KO] " RESET "| pipe read | return: %zd | content: '%s' | errno: %d\n", actual, buffer,
               actual_errno);
        errors++;
    }

    if (pipe(pipefd) == -1) {
        perror("pipe");
        errors++;
    } else {
        close(pipefd[1]);
        errno = EDOM;
        actual = ft_read(pipefd[0], buffer, 0);
        actual_errno = errno;
        close(pipefd[0]);
        if (actual == 0 && actual_errno == EDOM) {
            printf(GREEN BOLD "[OK] " RESET "| zero-byte read | return: 0 | errno unchanged\n");
        } else {
            printf(RED BOLD "[KO] " RESET "| zero-byte read | return: %zd | errno: %d\n", actual, actual_errno);
            errors++;
        }
    }

    errno = 0;
    ssize_t libc_result = read(-1, buffer, sizeof(buffer));
    int libc_errno = errno;
    errno = 0;
    actual = ft_read(-1, buffer, sizeof(buffer));
    actual_errno = errno;
    if (libc_result == -1 && actual == -1 && actual_errno == libc_errno) {
        printf(GREEN BOLD "[OK] " RESET "| invalid fd | return: %zd | errno: %d\n", actual, actual_errno);
    } else {
        printf(RED BOLD "[KO] " RESET "| invalid fd | libc: %zd/%d | ft: %zd/%d\n", libc_result, libc_errno, actual,
               actual_errno);
        errors++;
    }

    int invalid_pipe[2] = {-1, -1};
    if (pipe(invalid_pipe) == -1) {
        perror("pipe");
        errors++;
    } else {
        char byte = 'x';
        if (write(invalid_pipe[1], &byte, 1) != 1) {
            perror("write to pipe");
            errors++;
        }
        close(invalid_pipe[1]);
    }

    if (invalid_pipe[0] >= 0) {
        pid_t child = fork();
        if (child == -1) {
            perror("fork");
            errors++;
        } else if (child == 0) {
            errno = 0;
            (void)ft_read(invalid_pipe[0], (void*)1, 1);
            _exit(errno == EFAULT ? 0 : 1);
        } else {
            int status;
            if (waitpid(child, &status, 0) == -1) {
                perror("waitpid");
                errors++;
            } else if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                printf(GREEN BOLD "[OK] " RESET "| invalid buffer | errno: EFAULT\n");
            } else {
                printf(RED BOLD "[KO] " RESET "| invalid buffer | child status: 0x%x\n", status);
                errors++;
            }
        }
    }
    if (invalid_pipe[0] >= 0) close(invalid_pipe[0]);

    if (errors)
        printf(RED "%zu errors in ft_read\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_read\n" RESET);
}

void run_ft_atoi_base() {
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
}

void run_ft_list_push_front() {
    int values[] = {10, 20, 30};
    t_list* list = NULL;
    size_t errors = 0;

    pid_t child = fork();
    if (child == -1) {
        printf(RED BOLD "[KO] " RESET "| null begin_list | fork failed\n");
        errors++;
    } else if (child == 0) {
        ft_list_push_front(NULL, &values[0]);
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

    ft_list_push_front(&list, &values[0]);
    if (list == NULL || list->data != &values[0] || list->next != NULL) {
        printf(RED BOLD "[KO] " RESET "| push into empty list\n");
        errors++;
    } else {
        printf(GREEN BOLD "[OK] " RESET "| push into empty list\n");
    }

    ft_list_push_front(&list, &values[1]);
    ft_list_push_front(&list, &values[2]);
    if (list == NULL || list->data != &values[2] || list->next == NULL || list->next->data != &values[1] ||
        list->next->next == NULL || list->next->next->data != &values[0] || list->next->next->next != NULL) {
        printf(RED BOLD "[KO] " RESET "| pushes prepend nodes in order\n");
        errors++;
    } else {
        printf(GREEN BOLD "[OK] " RESET "| pushes prepend nodes in order\n");
    }

    ft_list_push_front(&list, NULL);
    if (list == NULL || list->data != NULL || list->next == NULL || list->next->data != &values[2]) {
        printf(RED BOLD "[KO] " RESET "| null data is stored in a new front node\n");
        errors++;
    } else {
        printf(GREEN BOLD "[OK] " RESET "| null data is stored in a new front node\n");
    }

    while (list != NULL) {
        t_list* next = list->next;
        free(list);
        list = next;
    }

    if (errors)
        printf(RED "%zu errors in ft_list_push_front\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_push_front\n" RESET);
}

void run_ft_list_size() {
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

    if (errors)
        printf(RED "%zu errors in ft_list_size\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_size\n" RESET);
}

static int compare_int_data(void* left, void* right) {
    int a = *(int*)left;
    int b = *(int*)right;
    return a - b;
}

static int list_matches_values(t_list* list, const int* values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (list == NULL || list->data == NULL || *(int*)list->data != values[i]) return 0;
        list = list->next;
    }
    return list == NULL;
}

static int list_contains_exact_nodes(t_list* list, t_list* const* nodes, size_t count) {
    size_t seen = 0;
    while (list != NULL) {
        size_t i = 0;
        while (i < count && list != nodes[i]) i++;
        if (i == count || (seen & ((size_t)1 << i))) return 0;
        seen |= (size_t)1 << i;
        list = list->next;
    }
    return seen == (((size_t)1 << count) - 1);
}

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

void run_ft_list_sort() {
    size_t errors = 0;

    t_list* empty = NULL;
    ft_list_sort(&empty, compare_int_data);
    if (empty == NULL)
        printf(GREEN BOLD "[OK] " RESET "| sort empty list\n");
    else {
        printf(RED BOLD "[KO] " RESET "| sort empty list\n");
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

    if (errors)
        printf(RED "%zu errors in ft_list_sort\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_sort\n" RESET);
}

static size_t remove_if_free_calls;

static void record_remove_if_free(void* data) {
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
        node->data = (void*)&values[i];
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
    ft_list_remove_if(&head, &target, compare_int_data, record_remove_if_free);
    int passed = list_matches_values(head, expected, expected_count) && remove_if_free_calls == expected_free_calls;

    while (head != NULL) {
        t_list* next = head->next;
        free(head);
        head = next;
    }

    printf("%s" BOLD "[%s] " RESET "| %s\n", passed ? GREEN : RED, passed ? "OK" : "KO", label);
    return passed;
}

void run_ft_list_remove_if() {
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

    if (errors)
        printf(RED "%zu errors in ft_list_remove_if\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_list_remove_if\n" RESET);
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

    printf(BOLD "ft_strdup\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-22s | %s\n", "Input", "Result");
    printf("------------------------------------------------------\n");
    run_ft_strdup();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_strcmp\n" RESET);
    printf("------------------------------------------------------\n");
    printf("     | %-18s | %-18s | %s\n", "String 1", "String 2", "Result");
    printf("------------------------------------------------------\n");
    run_ft_strcmp();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_write\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_write();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_read\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_read();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_atoi_base\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_atoi_base();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_push_front\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_list_push_front();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_size\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_list_size();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_sort\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_list_sort();
    printf("------------------------------------------------------\n\n");

    printf(BOLD "ft_list_remove_if\n" RESET);
    printf("------------------------------------------------------\n");
    run_ft_list_remove_if();
    printf("------------------------------------------------------\n\n");
}

int main(int argc, char** argv) {
    run_all_tests();
    return 0;
    (void)argc;
    (void)argv;
}

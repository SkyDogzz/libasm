#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests_bonus.h"

size_t run_ft_list_push_front(void) {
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

    t_list* before_null_begin = list;
    ft_list_push_front(NULL, NULL);
    if (list == before_null_begin)
        printf(GREEN BOLD "[OK] " RESET "| null begin_list with null data is ignored\n");
    else {
        printf(RED BOLD "[KO] " RESET "| null begin_list with null data is ignored\n");
        errors++;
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
    return errors;
}

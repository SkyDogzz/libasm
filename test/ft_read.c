#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests.h"

size_t run_ft_read(void) {
    const char message[] = "ft_read through a pipe\n";
    char buffer[sizeof(message)];
    int pipefd[2];
    size_t errors = 0;
    ssize_t actual;
    int actual_errno;

    errno = 0;
    actual = ft_read(-1, NULL, 0);
    actual_errno = errno;
    if (actual == -1 && actual_errno == EBADF) {
        printf(GREEN BOLD "[OK] " RESET "| invalid fd with zero count\n");
    } else {
        printf(RED BOLD "[KO] " RESET "| invalid fd with zero count | return: %zd | errno: %d\n", actual, actual_errno);
        errors++;
    }

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return errors + 1;
    }
    if (write(pipefd[1], message, sizeof(message) - 1) != (ssize_t)(sizeof(message) - 1)) {
        perror("write to pipe");
        close(pipefd[0]);
        close(pipefd[1]);
        return errors + 1;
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

    if (pipe(pipefd) == -1) {
        perror("pipe");
        errors++;
    } else {
        close(pipefd[1]);
        errno = EDOM;
        actual = ft_read(pipefd[0], buffer, sizeof(buffer));
        actual_errno = errno;
        close(pipefd[0]);
        if (actual == 0 && actual_errno == EDOM)
            printf(GREEN BOLD "[OK] " RESET "| EOF read | return: 0 | errno unchanged\n");
        else {
            printf(RED BOLD "[KO] " RESET "| EOF read | return: %zd | errno: %d\n", actual, actual_errno);
            errors++;
        }
    }

    if (errors)
        printf(RED "%zu errors in ft_read\n" RESET, errors);
    else
        printf(GREEN "no errors in ft_read\n" RESET);
    return errors;
}

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "tests.h"

size_t run_ft_write(void) {
    const char message[] = "ft_write through a pipe\n";
    char buffer[sizeof(message)];
    int pipefd[2];
    size_t errors = 0;
    ssize_t actual;
    int actual_errno;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return errors + 1;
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
    return errors;
}

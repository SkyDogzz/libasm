#ifndef LIBASM_H
#define LIBASM_H

#define GREEN "\033[32m"
#define RED "\033[31m"
#define BOLD "\033[1m"
#define RESET "\033[0m"

#include <sys/types.h>

size_t ft_strlen(const char* str);
char* ft_strcpy(char* dst, const char* src);
int ft_strcmp(const char* s1, const char* s2);
ssize_t ft_write(int fd, const void* buf, size_t count);
ssize_t ft_read(int fd, void* buf, size_t count);
char* ft_strdup(const char* s);

#endif

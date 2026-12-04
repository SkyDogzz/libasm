#ifndef LIBASM__H
#define LIBASM__H

#define GREEN "\033[32m"
#define RED "\033[31m"
#define BOLD "\033[1m"
#define RESET "\033[0m"

#include <sys/types.h>

typedef struct s_list {
    void* data;
    struct s_list* next;
} t_list;

size_t ft_strlen(const char* str);
char* ft_strcpy(char* dst, const char* src);
// TODO; int ft_strcmp(const char* s1, const char* s2);
// TODO; ssize_t ft_write(int fd, const void* buf, size_t count);
// TODO; ssize_t ft_read(int fd, void* buf, size_t count);
// TODO; char* ft_strdup(const char* s);
// TODO;
// TODO; int ft_atoi_base(char* str, char* base);
// TODO; void ft_list_push_front(t_list** begin_list, void* data);
// TODO; unsigned int ft_list_size(t_list* begin_list);
// TODO; void ft_list_sort(t_list** begin_list, int (*cmp)());
// TODO; void ft_list_remove_if(t_list** begin_list, void* data_ref, int (*cmp)(), void (*free_fct)(void*));

#endif

#ifndef LIBASM_H
#define LIBASM_H

#define GREEN "\033[32m"
#define RED "\033[31m"
#define BOLD "\033[1m"
#define RESET "\033[0m"

#include <sys/types.h>

typedef struct s_list {
    void* data;           // *data at ptr
    struct s_list* next;  // *next at ptr + 8
} t_list;

size_t ft_strlen(const char* str);
char* ft_strcpy(char* dst, const char* src);
int ft_strcmp(const char* s1, const char* s2);
ssize_t ft_write(int fd, const void* buf, size_t count);
ssize_t ft_read(int fd, void* buf, size_t count);
char* ft_strdup(const char* s);

int ft_atoi_base(char* str, char* base);
void ft_list_push_front(t_list** begin_list, void* data);
unsigned int ft_list_size(t_list* begin_list);
void ft_list_sort(t_list** begin_list, int (*cmp)(void*, void*));
void ft_list_remove_if(t_list** begin_list, void* data_ref, int (*cmp)(void*, void*), void (*free_fct)(void*));

#endif

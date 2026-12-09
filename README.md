# libasm

This project reimplements a selection of standard C library functions in
x86-64 assembly. It introduces NASM, the System V calling convention, and the
way C programs interact with low-level system calls.

The assembly sources use Intel syntax and are assembled as 64-bit ELF objects.
The resulting static library is named `libasm.a`.

## Requirements

- Linux x86-64
- NASM
- GCC and Make

## Build and test

Build the static library:

```sh
make
```

This builds the mandatory functions. To include the bonus functions in
`libasm.a`, use:

```sh
make bonus
```

Build and run the test program:

```sh
make test
```

Run the full suite, including bonus tests, with:

```sh
make test_bonus
```

To remove generated objects, the library, and the test executable, run
`make fclean`.

## Functions

### Mandatory

- `ft_strlen`, `ft_strcpy`, `ft_strcmp`
- `ft_write`, `ft_read`, including syscall error handling and `errno`
- `ft_strdup`, which allocates a copy of the input string

### Bonus

- `ft_atoi_base` converts a string using a supplied numeric base.
- `ft_list_push_front` and `ft_list_size` manage linked lists.
- `ft_list_sort` sorts list elements with a comparison callback.
- `ft_list_remove_if` removes matching elements using comparison and free callbacks.

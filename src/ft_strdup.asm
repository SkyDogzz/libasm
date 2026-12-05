extern malloc
extern ft_strlen
extern ft_strcpy
global ft_strdup

section .text

; char* ft_strdup(const char* s);
ft_strdup:
    push    r12
    mov     r12, rdi

    call    ft_strlen

    inc     rax
    mov     rdi, rax

    call    malloc wrt ..plt
    test    rax, rax
    jz      .return

    mov     rdi, rax
    mov     rsi, r12
    call    ft_strcpy

.return:
    pop     r12
    ret

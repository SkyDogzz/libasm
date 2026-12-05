extern malloc
extern ft_strlen
extern ft_strcpy
global ft_strdup

section .text

; char* ft_strdup(const char* s);
ft_strdup:
    push    r12
    push    r13
    sub     rsp, 8
    mov     r12, rdi

    call    ft_strlen

    inc     rax
    mov     rdi, rax

    call    malloc wrt ..plt
    test    rax, rax
    jz      .zero
    mov     r13, rax

    mov     rdi, rax
    mov     rsi, r12
    call    ft_strcpy

    mov     rax, r13
    jmp     .return

.zero:
.return:
    add     rsp, 8
    pop     r13
    pop     r12
    ret

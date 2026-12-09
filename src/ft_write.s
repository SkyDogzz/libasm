extern __errno_location
global ft_write

section .text

ft_write:
    sub     rsp, 8
    mov     eax, 1
    ; rdi, rsi, rdx already setted
    syscall

    cmp     rax, 0
    jge     .end

.error:
    neg     rax
    mov     [rsp], eax
    call    __errno_location wrt ..plt
    mov     edx, [rsp]
    mov     [rax], edx
    mov     rax, -1

.end:
    add     rsp, 8
    ret

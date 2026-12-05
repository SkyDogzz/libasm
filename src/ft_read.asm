extern __errno_location
global ft_read

section .text

ft_read:
    sub     rsp, 8
    xor     eax, eax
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

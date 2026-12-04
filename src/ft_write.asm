extern __errno_location
global ft_write

section .text

ft_write:
    sub     rsp, 8
    mov     rax, 1
    ; rdi, rsi, rdx already setted
    syscall

    cmp     rax, 0
    jl      .error
    jmp     .end

.error:
    neg     rax
    mov     rdi, rax
    call    __errno_location wrt ..plt
    mov     [rax], rdi
    mov     rax, -1

.end:
    add     rsp, 8
    ret

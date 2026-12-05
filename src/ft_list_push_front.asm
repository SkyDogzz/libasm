extern malloc
global ft_list_push_front

section .text

ft_list_push_front:
    push    rbp
    mov     rbp, rsp
    push    r12
    push    r13

    test    rdi, rdi
    jz      .end


    mov     r12, rdi
    mov     r13, rsi

    mov     rdi, 16
    call    malloc wrt ..plt
    test    rax, rax
    jz      .end

    mov     [rax], r13
    mov     rdi, [r12]
    mov     [rax + 8], rdi
    mov     [r12], rax

.end:
    pop     r13
    pop     r12
    pop     rbp
    ret

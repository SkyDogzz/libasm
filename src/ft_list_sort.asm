global ft_list_sort

section .text

ft_list_sort:
    push    rbp
    mov     rbp, rsp
    sub     rsp, 48

    test    rdi, rdi
    jz      .end
    cmp     qword [rdi], 0
    jz      .end
    test    rsi, rsi
    jz      .end

    mov     [rsp + 32], rdi    ; begin_list
    mov     [rsp + 40], rsi    ; cmp

.loop_bubble:
    mov     qword [rsp], 0     ; changed = 0

    mov     rax, [rsp + 32]
    mov     [rsp + 8], rax     ; previous = begin_list

    mov     rax, [rax]
    mov     [rsp + 16], rax    ; actual = *begin_list

.loop_compare:
    mov     rax, [rsp + 16]    ; actual
    mov     rdx, [rax + 8]     ; actual->next

    test    rdx, rdx
    jz      .end_compare

    mov     [rsp + 24], rdx    ; next = actual->next

    mov     rdi, [rax]         ; actual->data
    mov     rsi, [rdx]         ; next->data
    call    [rsp + 40]         ; cmp(actual->data, next->data)

    cmp     eax, 0
    jle     .no_swap

.swap:
    mov     rax, [rsp + 16]    ; actual
    mov     rdx, [rsp + 24]    ; next
    mov     rcx, [rsp + 8]     ; previous

    mov     r8, [rdx + 8]
    mov     [rax + 8], r8      ; actual->next = next->next

    mov     [rdx + 8], rax     ; next->next = actual
    mov     [rcx], rdx         ; *previous = next

    lea     rax, [rdx + 8]
    mov     [rsp + 8], rax     ; previous = &next->next

    mov     qword [rsp], 1     ; changed = 1

    jmp     .loop_compare

.no_swap:
    mov     rax, [rsp + 16]
    lea     rax, [rax + 8]
    mov     [rsp + 8], rax     ; previous = &actual->next

    mov     rax, [rsp + 24]
    mov     [rsp + 16], rax    ; actual = next

    jmp     .loop_compare

.end_compare:
    cmp     qword [rsp], 0
    jnz     .loop_bubble

.end:
    leave
    ret

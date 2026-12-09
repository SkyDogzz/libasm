extern free
global ft_list_remove_if

section .text

ft_list_remove_if:
    push    rbp
    mov     rbp, rsp
    sub     rsp, 48

    test    rdi, rdi
    jz      .end
    test    rdx, rdx
    jz      .end
    test    rcx, rcx
    jz      .end

    mov     [rsp], rdi         ; link
    mov     [rsp + 16], rdx    ; cmp
    mov     [rsp + 24], rcx    ; free_fct
    mov     [rsp + 32], rsi    ; data_ref

.loop:
    mov     rax, [rsp]         ; link
    mov     rax, [rax]         ; *link
    test    rax, rax
    jz      .end

    mov     [rsp + 8], rax     ; node = *link

    mov     rdi, [rax]         ; node->data
    mov     rsi, [rsp + 32]    ; data_ref
    call    [rsp + 16]         ; cmp(node->data, data_ref)

    test    eax, eax
    jnz     .dont_free

.free:
    mov     rax, [rsp + 8]     ; node
    mov     rcx, [rsp]         ; link
    mov     rdx, [rax + 8]     ; node->next
    mov     [rcx], rdx         ; *link = node->next

    mov     rdi, [rax]         ; node->data
    call    [rsp + 24]         ; free_fct(node->data)

    mov     rdi, [rsp + 8]     ; node
    call    free wrt ..plt     ; free(node)

    jmp     .loop

.dont_free:
    mov     rax, [rsp + 8]     ; node
    lea     rax, [rax + 8]     ; &node->next
    mov     [rsp], rax         ; link = &node->next

    jmp     .loop

.end:
    leave
    ret

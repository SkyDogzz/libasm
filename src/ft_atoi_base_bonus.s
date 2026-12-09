extern ft_strlen
global ft_atoi_base

section .text

ft_isspace:
    cmp     rdi, ' '
    jz      .true

    cmp     rdi, 9
    jb      .false
    cmp     rdi, 13
    ja      .false              ; is not space if not between 9 and
                                            ; 13

.true:
    mov     eax, 1
    ret

.false:
    xor     eax, eax
    ret

is_valid_char:    ; (rdi = address base str + index)
    movzx   eax, byte [rdi]
    cmp     eax, ' '
    jbe     .error              ; space or nonprintable control character
    cmp     eax, 126
    ja      .error              ; outside printable ASCII
    cmp     eax, '+'
    je      .error
    cmp     eax, '-'
    je      .error
    mov     eax, 1
    ret

.error:
    xor     eax, eax
    ret

does_repeat:    ; (rdi = address base str + index)
    mov     al, byte [rdi]      ; char to check for

    mov     ecx, 1              ; start counter at 1 (dont check the
                                            ; first char)
.loop:
    mov     dl, byte [rdi + rcx]
    cmp     dl, 0               ; if end reached, didnt find repeat
    jz      .done
    cmp     al, dl
    jz      .repeat
    inc     rcx
    jmp     .loop

.done:
    xor     eax, eax
    ret

.repeat:
    mov     eax, 1
    ret

is_base_valid:    ; (rdi = address base str)
    push    rbp
    mov     rbp, rsp            ; save caller stack frame

    push    r12
    push    r13

    mov     r12, rdi            ; save rdi in r12

    xor     r13d, r13d
.loop:
    cmp     byte [r12 + r13], 0
    jz      .done
    lea     rdi, [r12 + r13]
    call    is_valid_char
    test    rax, rax
    jz      .error

    lea     rdi, [r12 + r13]
    call    does_repeat
    test    rax, rax
    jnz     .error

    inc     r13
    jmp     .loop

.done:
    cmp     r13, 2
    jb      .error              ; base needs at least two characters
    mov     eax, 1
    jmp     .end

.error:
    xor     eax, eax

.end:
    pop     r13
    pop     r12                 ; pop restore caller r12 and
                                            ; reallign stack

    pop     rbp                 ; restore stack frame
    ret


find_in_base:
    xor     ecx, ecx

.loop:
    cmp     byte [rsi + rcx], 0
    jz      .not_found

    cmp     byte [rsi + rcx], dil
    jz      .found

    inc     rcx
    jmp     .loop

.found:
    mov     rax, rcx
    ret

.not_found:
    mov     rax, -1
    ret

ft_atoi_base:
    push    rbp
    mov     rbp, rsp
    push    r12
    push    r13
    push    r14
    push    r15
    sub     rsp, 16

    mov     r12, rdi            ; string pointer
    mov     r13, rsi            ; base pointer

    mov     rdi, r13
    call    is_base_valid
    test    eax, eax
    jz      .error

    mov     qword [rsp], 0      ; result

    mov     rdi, r13
    call    ft_strlen
    mov     r14, rax            ; base length

    mov     r15, 1              ; sign

.loop_whitespace:
    movzx   edi, byte [r12]
    call    ft_isspace
    test    eax, eax
    jz      .done_whitespace
    inc     r12
    jmp     .loop_whitespace

.done_whitespace:

    cmp     byte [r12], '-'
    jz      .minus

    cmp     byte [r12], '+'
    jz      .plus
    jmp     .sign_end

.minus:
    mov     r15, -1
    inc     r12
    jmp     .sign_end

.plus:
    inc     r12

.sign_end:

.loop:
    cmp     byte [r12], 0
    jz      .done

    movzx   edi, byte [r12]
    mov     rsi, r13
    call    find_in_base

    cmp     rax, -1
    je      .done

    mov     rdx, [rsp]
    imul    rdx, r14
    add     rdx, rax
    mov     [rsp], rdx

    inc     r12
    jmp     .loop

.done:
    mov     rax, [rsp]
    imul    rax, r15
    jmp     .end

.error:
    xor     eax, eax

.end:
    add     rsp, 16
    pop     r15
    pop     r14
    pop     r13
    pop     r12
    pop     rbp
    ret

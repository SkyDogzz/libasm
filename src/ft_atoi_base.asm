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

ft_issign:    ; just check if char is '-' or '+'
    cmp     rdi, '-'
    jz      .true
    cmp     rdi, '+'
    jz      .true

    xor     eax, eax
    ret

.true:
    mov     eax, 1
    ret

ft_isprint:    ; printable are from 32 to 126
    cmp     rdi, 32
    jb      .false
    cmp     rdi, 126
    ja      .false

    mov     eax, 1
    ret

.false:
    xor     eax, eax
    ret

is_valid_char:    ; (rdi = address base str + index)
    push    rbp
    mov     rbp, rsp

    push    r12
    sub     rsp, 8

    mov     r12b, byte [rdi]    ; load char

    movzx   rdi, r12b
    call    ft_isprint
    cmp     rax, 1
    jnz     .error              ; char invalid if not printable

    movzx   rdi, r12b
    call    ft_isspace
    cmp     rax, 1
    jz      .error              ; char invalid if whitespace

    movzx   rdi, r12b
    call    ft_issign
    cmp     rax, 1
    jz      .error              ; char invalid if '-' or '+'

    jmp     .valid

.error:
    xor     eax, eax
    jmp     .end

.valid:
    mov     eax, 1
    jmp     .end

.end:
    add     rsp, 8
    pop     r12

    pop     rbp
    ret

does_repeat:    ; (rdi = address base str + index)
    push    r12
    mov     al, byte [rdi]      ; char to check for

    mov     ecx, 1              ; start counter at 1 (dont check the
                                            ; first char)
.loop:
    mov     r12b, byte [rdi + rcx]
    cmp     r12b, 0             ; if end reached, didnt find repeat
    jz      .done
    cmp     al, r12b
    jz      .repeat
    inc     rcx
    jmp     .loop

.done:
    xor     eax, eax
    pop     r12
    ret

.repeat:
    mov     eax, 1
    pop     r12
    ret

is_base_valid:    ; (rdi = address base str)
    push    rbp
    mov     rbp, rsp            ; save caller stack frame

    push    r12
    push    r13

    mov     r12, rdi            ; save rdi in r12

    call    ft_strlen
    cmp     rax, 1
    jbe     .error              ; if ft_strlen(rdi) <= 1 ret false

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
    jmp     .valid              ; not jmp yet, base is good

.error:
    xor     eax, eax
    jmp     .end                ; wrong base

.valid:
    mov     eax, 1
    jmp     .end                ; good base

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

; TODO: skip whitespace
.loop_whitespace:
    movzx   edi, byte [r12]
    call    ft_isspace
    cmp     rax, 1
    jnz     .done_whitespace
    inc     r12
    jmp     .loop_whitespace

.done_whitespace:

    ; TODO: handle signs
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

extern ft_strlen
global ft_atoi_base

section .text

ft_isspace:
    cmp     rdi, 20             ; space
    jz      .true

    cmp     rdi, 8
    jb      .false
    cmp     rdi, 12
    ja      .false              ; is not space if not between 8 and 12

.true:
    mov     rax, 1
    ret

.false:
    mov     rax, 0
    ret

ft_issign:    ; just check if char is '-' or '+'
    cmp     rdi, '-'
    jz      .true
    cmp     rdi, '+'
    jz      .true

    mov     rax, 0
    ret

.true:
    mov     rax, 1
    ret

ft_isprint:    ; printable are from 32 to 126
    cmp     rdi, 32
    jb      .false
    cmp     rdi, 126
    ja      .false

    mov     rax, 1
    ret

.false:
    mov     rax, 0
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

.error:
    mov     rax, 0
    jmp     .end

.valid:
    mov     rax, 1
    jmp     .end

.end:
    add     rsp, 8
    pop     r12

    pop     rbp
    ret

does_repeat:    ; (rdi = address base str + index)
    push    r12
    mov     al, byte [rdi]      ; char to check for

    mov     ecx, 1              ; start counter at 1 (dont check the first char)
.loop:
    mov     r12b, byte [rdi + rcx]
    cmp     r12b, 0             ; if end reached, didnt find repeat
    jz      .done
    cmp     al, r12b
    jz      .repeat
    inc     rcx
    jmp     .loop

.done:
    mov     rax, 0
    ret

.repeat:
    mov     rax, 1
    ret

is_base_valid:    ; (rdi = address base str)
    push    rbp
    mov     rbp, rsp            ; save caller stack frame

    push    r12
    sub     rsp, 8              ; save r12 for use and realign stack

    mov     r12, rdi            ; save rdi in r12

    call    ft_strlen
    cmp     rax, 1
    jng     .error              ; if ft_strlen(rdi) <= 1 ret false

    xor     ecx, ecx
.loop:
    mov     rdi, r12            ; get rdi from r12 (address base str)
    mov     dil, byte [rdi + rcx]
    call    is_valid_char
    cmp     rax, 0
    jz      .error

    mov     rdi, r12            ; get rdi from r12 (address base str)
    mov     rdi, [rdi + rcx]
    call    does_repeat
    cmp     rax, 0
    jnz     .error

    inc     rcx
    jmp     .loop

.done:
    jmp     .valid              ; not jmp yet, base is good

.error:
    mov     rax, 0
    jmp     .end                ; wrong base

.valid:
    mov     rax, 1
    jmp     .end                ; good base

.end:
    add     rsp, 8
    pop     r12                 ; pop restore caller r12 and reallign stack

    pop     rbp                 ; restore stack frame
    ret

ft_atoi_base:
    ; int ft_atoi_base(char* str, char* base);
    push    rbp
    mov     rbp, rsp

    call    is_base_valid
    cmp     rax, 0
    jz      .error
    mov     rax, 1
    jmp     .end

.error:
    mov     rax, 0
    jmp     .end

.end:
    pop     rbp
    ret

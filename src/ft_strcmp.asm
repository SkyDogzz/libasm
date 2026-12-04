global ft_strcmp

section .text

; int ft_strcmp(const char* s1, const char* s2);
ft_strcmp:
    xor     eax, eax
    xor     ecx, ecx

.loop:
    mov     al, byte [rdi + rcx]
    cmp     al, 0
    jz      .done
    cmp     al, byte [rsi + rcx]
    jnz     .done
    inc     rcx
    jmp     .loop

.done:
.done:
    movzx   eax, byte [rdi + rcx]
    movzx   edx, byte [rsi + rcx]
    sub     eax, edx
    ret

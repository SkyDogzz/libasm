global ft_strcpy

section .text

ft_strcpy:
    xor ecx, ecx

.loop:
    cmp byte [rsi + rcx], 0
    mov al, byte [rsi + rcx]
    jz  .done
    mov [rdi + rcx], al
    inc rcx
    jmp .loop

.done:
    mov byte [rdi + rcx], 0
    mov rax, rdi
    ret

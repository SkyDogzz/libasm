global ft_strcpy

section .text

ft_strcpy:
    xor ecx, ecx

.loop:
    mov al, byte [rsi + rcx]
    cmp al, 0
    jz  .done
    mov [rdi + rcx], al
    inc rcx
    jmp .loop

.done:
    mov byte [rdi + rcx], 0
    mov rax, rdi
    ret

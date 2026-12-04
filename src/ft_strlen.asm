global ft_strlen

section .text

ft_strlen:
    mov ecx, ecx

.loop:
    cmp byte [rdi + rcx], 0
    jz  .end
    inc rcx
    jmp .loop

.end:
    mov rax, rcx
    ret

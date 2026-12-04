global ft_strlen

section .text

ft_strlen:
    xor ecx, ecx

.loop:
    cmp byte [rdi + rcx], 0
    jz  .done
    inc rcx
    jmp .loop

.done:
    mov rax, rcx
    ret

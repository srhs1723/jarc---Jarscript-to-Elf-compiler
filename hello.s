section .data
    number_format db "%lld", 10, 0

section .text
    global main
    extern printf

main:
    ; print number 42
    mov rdi, number_format
    mov rsi, 42
    xor rax, rax
    call printf

    ; exit
    mov rax, 60
    xor rdi, rdi
    syscall

section .data
    number_format db "%lld", 10, 0

section .text
    global main
    extern printf
    extern exit

main:
    ; print number 42
    mov rdi, number_format
    mov rsi, 42
    xor rax, rax
    call printf

    ; exit
    mov rdi, 0
    call exit

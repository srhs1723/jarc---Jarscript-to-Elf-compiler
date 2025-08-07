#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "codegen.h"
#include "ast.h"

static void generate_node(Node* node, FILE* outfile);
static void generate_program(Program* program, FILE* outfile);
static void generate_expression_statement(ExpressionStatement* stmt, FILE* outfile);
static void generate_call_expression(CallExpression* expr, FILE* outfile);

int generate_code(Program* program, const char* output_filename) {
    FILE* outfile = fopen(output_filename, "w");
    if (outfile == NULL) {
        perror("Failed to open output file");
        return -1;
    }

    generate_program(program, outfile);

    fclose(outfile);
    return 0;
}

static void generate_program(Program* program, FILE* outfile) {
    // Boilerplate assembly header
    fprintf(outfile, "section .data\n");
    fprintf(outfile, "    number_format db \"%%lld\", 10, 0\n");
    fprintf(outfile, "\n");
    fprintf(outfile, "section .text\n");
    fprintf(outfile, "    global main\n");
    fprintf(outfile, "    extern printf\n");
    fprintf(outfile, "\n");
    fprintf(outfile, "main:\n");

    // Generate code for each statement in the program
    for (int i = 0; i < program->statement_count; i++) {
        generate_node(program->statements[i], outfile);
    }

    // Boilerplate assembly footer (exit syscall)
    fprintf(outfile, "\n");
    fprintf(outfile, "    ; exit\n");
    fprintf(outfile, "    mov rax, 60\n");
    fprintf(outfile, "    xor rdi, rdi\n");
    fprintf(outfile, "    syscall\n");
}

static void generate_node(Node* node, FILE* outfile) {
    if (node == NULL) return;

    switch (node->type) {
        case NODE_EXPRESSION_STATEMENT:
            generate_expression_statement((ExpressionStatement*)node, outfile);
            break;
        case NODE_CALL_EXPRESSION:
            generate_call_expression((CallExpression*)node, outfile);
            break;
        default:
            fprintf(stderr, "Code generation not implemented for this node type yet: %d\n", node->type);
            break;
    }
}

static void generate_expression_statement(ExpressionStatement* stmt, FILE* outfile) {
    generate_node(stmt->expression, outfile);
}

static void generate_call_expression(CallExpression* expr, FILE* outfile) {
    // For now, we only support print(number)
    if (expr->function->type == NODE_IDENTIFIER) {
        Identifier* ident = (Identifier*)expr->function;
        if (strncmp(ident->token.literal, "print", 5) == 0) {
            if (expr->argument_count == 1 && expr->arguments[0]->type == NODE_INTEGER_LITERAL) {
                IntegerLiteral* arg = (IntegerLiteral*)expr->arguments[0];
                fprintf(outfile, "    ; print number %lld\n", arg->value);
                fprintf(outfile, "    mov rdi, number_format\n");
                fprintf(outfile, "    mov rsi, %lld\n", arg->value);
                fprintf(outfile, "    xor rax, rax\n");
                fprintf(outfile, "    call printf\n");
            }
        }
    }
}

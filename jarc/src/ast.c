#include <stdlib.h>
#include "ast.h"

void free_node(Node* node);

void free_program(Program* program) {
    if (program == NULL) return;
    for (int i = 0; i < program->statement_count; i++) {
        free_node(program->statements[i]);
    }
    if (program->statements) {
        free(program->statements);
    }
    free(program);
}

void free_expression_statement(ExpressionStatement* stmt) {
    if (stmt == NULL) return;
    free_node(stmt->expression);
    free(stmt);
}

void free_call_expression(CallExpression* expr) {
    if (expr == NULL) return;
    free_node(expr->function);
    for (int i = 0; i < expr->argument_count; i++) {
        free_node(expr->arguments[i]);
    }
    if (expr->arguments) {
        free(expr->arguments);
    }
    free(expr);
}

void free_identifier(Identifier* ident) {
    if (ident == NULL) return;
    free(ident);
}

void free_integer_literal(IntegerLiteral* literal) {
    if (literal == NULL) return;
    free(literal);
}


void free_node(Node* node) {
    if (node == NULL) return;

    switch (node->type) {
        case NODE_PROGRAM:
            // This case should be handled by free_program directly
            break;
        case NODE_EXPRESSION_STATEMENT:
            free_expression_statement((ExpressionStatement*)node);
            break;
        case NODE_CALL_EXPRESSION:
            free_call_expression((CallExpression*)node);
            break;
        case NODE_IDENTIFIER:
            free_identifier((Identifier*)node);
            break;
        case NODE_INTEGER_LITERAL:
            free_integer_literal((IntegerLiteral*)node);
            break;
        // no default
    }
}

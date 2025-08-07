#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "ast.h"

static void parser_next_token(Parser* p);
static ExpressionStatement* parse_expression_statement(Parser* p);


Parser* new_parser(Lexer* l) {
    Parser* p = malloc(sizeof(Parser));
    p->l = l;
    p->errors = NULL;
    p->error_count = 0;

    // Read two tokens, so curToken and peekToken are both set
    parser_next_token(p);
    parser_next_token(p);

    return p;
}

void free_parser(Parser* p) {
    // free errors
    for (int i = 0; i < p->error_count; i++) {
        free(p->errors[i]);
    }
    if (p->errors) {
        free(p->errors);
    }
    free(p);
}


static void parser_next_token(Parser* p) {
    p->curToken = p->peekToken;
    p->peekToken = next_token(p->l);
}

Program* parse_program(Parser* p) {
    Program* program = malloc(sizeof(Program));
    program->node.type = NODE_PROGRAM;
    program->statements = NULL;
    program->statement_count = 0;

    while (p->curToken.type != TOKEN_EOF) {
        Node* stmt = (Node*)parse_expression_statement(p);
        if (stmt != NULL) {
            program->statement_count++;
            program->statements = realloc(program->statements, program->statement_count * sizeof(Node*));
            program->statements[program->statement_count - 1] = stmt;
        }
    }

    return program;
}

static ExpressionStatement* parse_expression_statement(Parser* p) {

    if (p->curToken.type != TOKEN_PRINT) {
        // Not a print statement, skip until semicolon
        while(p->curToken.type != TOKEN_SEMICOLON && p->curToken.type != TOKEN_EOF) {
            parser_next_token(p);
        }
        if(p->curToken.type == TOKEN_SEMICOLON) {
            parser_next_token(p);
        }
        return NULL;
    }

    ExpressionStatement* stmt = malloc(sizeof(ExpressionStatement));
    stmt->node.type = NODE_EXPRESSION_STATEMENT;
    stmt->token = p->curToken;


    Identifier* ident = malloc(sizeof(Identifier));
    ident->node.type = NODE_IDENTIFIER;
    ident->token = p->curToken;

    if (p->peekToken.type != TOKEN_LPAREN) {
        free(stmt);
        free(ident);
        return NULL;
    }
    parser_next_token(p);

    parser_next_token(p); // current token is now '('

    if (p->curToken.type != TOKEN_INT) {
        free(stmt);
        free(ident);
        return NULL;
    }

    IntegerLiteral* arg = malloc(sizeof(IntegerLiteral));
    arg->node.type = NODE_INTEGER_LITERAL;
    arg->token = p->curToken;
    char* literal_str = malloc(p->curToken.length + 1);
    strncpy(literal_str, p->curToken.literal, p->curToken.length);
    literal_str[p->curToken.length] = '\0';
    arg->value = atoll(literal_str);
    free(literal_str);


    CallExpression* call_expr = malloc(sizeof(CallExpression));
    call_expr->node.type = NODE_CALL_EXPRESSION;
    call_expr->token = ident->token;
    call_expr->function = (Node*)ident;
    call_expr->argument_count = 1;
    call_expr->arguments = malloc(sizeof(Node*));
    call_expr->arguments[0] = (Node*)arg;

    stmt->expression = (Node*)call_expr;

    if (p->peekToken.type != TOKEN_RPAREN) {
        // free everything
        return NULL;
    }
    parser_next_token(p); // current token is now the integer

    parser_next_token(p); // current token is now ')'

    if (p->peekToken.type == TOKEN_SEMICOLON) {
        parser_next_token(p);
    }
    parser_next_token(p); // Consume the semicolon or the rparen

    return stmt;
}

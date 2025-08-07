#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"

typedef struct {
    Lexer* l;
    Token curToken;
    Token peekToken;
    // for error handling
    char** errors;
    int error_count;
} Parser;

Parser* new_parser(Lexer* l);
void free_parser(Parser* p);
Program* parse_program(Parser* p);

#endif // PARSER_H

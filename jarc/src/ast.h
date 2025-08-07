#ifndef AST_H
#define AST_H

#include "lexer.h"

// Node types
typedef enum {
    NODE_PROGRAM,
    NODE_EXPRESSION_STATEMENT,
    NODE_CALL_EXPRESSION,
    NODE_IDENTIFIER,
    NODE_INTEGER_LITERAL,
} NodeType;

// Forward declaration
struct Node;

// The base Node struct
typedef struct Node {
    NodeType type;
} Node;


typedef struct {
    Node node;
    Node** statements;
    int statement_count;
} Program;

typedef struct {
    Node node;
    Token token; // The first token of the expression
    struct Node* expression;
} ExpressionStatement;

typedef struct {
    Node node;
    Token token; // The TOKEN_IDENT token for the function name
    Node* function; // Identifier
    Node** arguments;
    int argument_count;
} CallExpression;

typedef struct {
    Node node;
    Token token; // The TOKEN_IDENT token
} Identifier;

typedef struct {
    Node node;
    Token token; // The TOKEN_INT token
    long long value;
} IntegerLiteral;


// Function to free the AST
void free_program(Program* program);

#endif // AST_H

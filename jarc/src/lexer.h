#ifndef LEXER_H
#define LEXER_H

typedef enum {
    TOKEN_EOF,
    TOKEN_ILLEGAL,

    // Literals
    TOKEN_IDENT,
    TOKEN_INT,
    TOKEN_STRING,

    // Operators
    TOKEN_ASSIGN,   // =
    TOKEN_PLUS,     // +
    TOKEN_MINUS,    // -
    TOKEN_ASTERISK, // *
    TOKEN_SLASH,    // /

    // Delimiters
    TOKEN_LPAREN,   // (
    TOKEN_RPAREN,   // )
    TOKEN_LBRACE,   // {
    TOKEN_RBRACE,   // }
    TOKEN_COMMA,    // ,
    TOKEN_SEMICOLON, // ;

    // Keywords
    TOKEN_FUNC,
    TOKEN_LET,
    TOKEN_RETURN,
    TOKEN_PRINT,
} TokenType;

typedef struct {
    TokenType type;
    const char* literal; // Pointer into the original source
    int length;          // Length of the literal
    int line;
} Token;

typedef struct {
    const char* input;
    int position;      // current position in input (points to current char)
    int readPosition;  // current reading position in input (after current char)
    char ch;           // current char under examination
    int line;
} Lexer;

Lexer* new_lexer(const char* input);
Token next_token(Lexer* l);
void free_lexer(Lexer* l);

#endif // LEXER_H

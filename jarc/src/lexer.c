#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "lexer.h"

void read_char(Lexer* l);

Lexer* new_lexer(const char* input) {
    Lexer* l = malloc(sizeof(Lexer));
    l->input = input;
    l->position = 0;
    l->readPosition = 0;
    l->line = 1;
    read_char(l);
    return l;
}

void free_lexer(Lexer* l) {
    free(l);
}

void read_char(Lexer* l) {
    if (l->readPosition >= (int)strlen(l->input)) {
        l->ch = 0; // EOF
    } else {
        l->ch = l->input[l->readPosition];
    }
    l->position = l->readPosition;
    l->readPosition += 1;
}

Token new_token(TokenType type, const char* literal, int length, int line) {
    Token tok;
    tok.type = type;
    tok.literal = literal;
    tok.length = length;
    tok.line = line;
    return tok;
}

void skip_whitespace(Lexer* l) {
    while (l->ch == ' ' || l->ch == '\t' || l->ch == '\n' || l->ch == '\r') {
        if (l->ch == '\n') {
            l->line++;
        }
        read_char(l);
    }
}

TokenType lookup_ident(const char* ident, int length) {
    // A simple way to check for keywords.
    // A hash table would be more efficient for a larger set of keywords.
    switch (length) {
        case 3:
            if (strncmp(ident, "let", 3) == 0) return TOKEN_LET;
            break;
        case 4:
            if (strncmp(ident, "func", 4) == 0) return TOKEN_FUNC;
            break;
        case 5:
            if (strncmp(ident, "print", 5) == 0) return TOKEN_PRINT;
            break;
        case 6:
            if (strncmp(ident, "return", 6) == 0) return TOKEN_RETURN;
            break;
    }
    return TOKEN_IDENT;
}

Token read_identifier(Lexer* l) {
    int position = l->position;
    while (isalpha(l->ch) || l->ch == '_') {
        read_char(l);
    }
    int length = l->position - position;
    const char* literal = &l->input[position];
    TokenType type = lookup_ident(literal, length);
    return new_token(type, literal, length, l->line);
}

Token read_number(Lexer* l) {
    int position = l->position;
    while (isdigit(l->ch)) {
        read_char(l);
    }
    int length = l->position - position;
    const char* literal = &l->input[position];
    return new_token(TOKEN_INT, literal, length, l->line);
}

Token next_token(Lexer* l) {
    Token tok;

    skip_whitespace(l);

    const char* current_char_ptr = &l->input[l->position];

    switch (l->ch) {
        case '=':
            tok = new_token(TOKEN_ASSIGN, current_char_ptr, 1, l->line);
            break;
        case '+':
            tok = new_token(TOKEN_PLUS, current_char_ptr, 1, l->line);
            break;
        case '-':
            tok = new_token(TOKEN_MINUS, current_char_ptr, 1, l->line);
            break;
        case '*':
            tok = new_token(TOKEN_ASTERISK, current_char_ptr, 1, l->line);
            break;
        case '/':
            tok = new_token(TOKEN_SLASH, current_char_ptr, 1, l->line);
            break;
        case '(':
            tok = new_token(TOKEN_LPAREN, current_char_ptr, 1, l->line);
            break;
        case ')':
            tok = new_token(TOKEN_RPAREN, current_char_ptr, 1, l->line);
            break;
        case '{':
            tok = new_token(TOKEN_LBRACE, current_char_ptr, 1, l->line);
            break;
        case '}':
            tok = new_token(TOKEN_RBRACE, current_char_ptr, 1, l->line);
            break;
        case ',':
            tok = new_token(TOKEN_COMMA, current_char_ptr, 1, l->line);
            break;
        case ';':
            tok = new_token(TOKEN_SEMICOLON, current_char_ptr, 1, l->line);
            break;
        case 0:
            tok = new_token(TOKEN_EOF, "", 0, l->line);
            break;
        default:
            if (isalpha(l->ch) || l->ch == '_') {
                return read_identifier(l);
            } else if (isdigit(l->ch)) {
                return read_number(l);
            } else {
                tok = new_token(TOKEN_ILLEGAL, current_char_ptr, 1, l->line);
            }
    }

    read_char(l);
    return tok;
}

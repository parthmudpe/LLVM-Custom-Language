#ifndef LEXER_H
#define LEXER_H
#include <cstddef>
#include <string>

enum class TokenType {
    LET,
    IF,
    WHILE,
    PRINT,

    IDENTIFIER,
    NUMBER,

    ASSIGN,

    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    MODULO,

    LESS,
    GREATER,
    LESS_EQUAL,
    GREATER_EQUAL,
    EQUAL_EQUAL,
    NOT_EQUAL,

    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    SEMICOLON,

    END_OF_FILE,
    UNKNOWN
};
struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
private:
    std::string source;
    size_t position;

    char currentChar() const;
    void advance();
    void skipWhitespace();
    Token scanIdentifierOrKeyword();
    Token scanNumber();
    Token scanOperatorOrSymbol();

public:
    Lexer(const std::string& source);
    Token nextToken();
};

std::string tokenTypeToString(TokenType type);

#endif
#include "lexer.h"
#include <cctype>
#include <unordered_map>

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::LET: return "LET";
        case TokenType::IF: return "IF";
        case TokenType::WHILE: return "WHILE";
        case TokenType::PRINT: return "PRINT";

        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";

        case TokenType::ASSIGN: return "ASSIGN";

        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::MULTIPLY: return "MULTIPLY";
        case TokenType::DIVIDE: return "DIVIDE";
        case TokenType::MODULO: return "MODULO";

        case TokenType::LESS: return "LESS";
        case TokenType::GREATER: return "GREATER";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case TokenType::NOT_EQUAL: return "NOT_EQUAL";

        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::SEMICOLON: return "SEMICOLON";

        case TokenType::END_OF_FILE: return "EOF";
        case TokenType::UNKNOWN: return "UNKNOWN";
    }

    return "UNKNOWN";
}

Lexer::Lexer(const std::string& source)
    : source(source), position(0) {}

char Lexer::currentChar() const {
    if (position >= source.length()) {
        return '\0';
    }

    return source[position];
}

void Lexer::advance() {
    if (position < source.length()) {
        position++;
    }
}

void Lexer::skipWhitespace() {
    while (std::isspace(static_cast<unsigned char>(currentChar()))) {
        advance();
    }
}

Token Lexer::scanIdentifierOrKeyword() {
    std::string value;

    while (std::isalnum(static_cast<unsigned char>(currentChar())) ||
           currentChar() == '_') {
        value += currentChar();
        advance();
    }

    static const std::unordered_map<std::string, TokenType> keywords = {
        {"let", TokenType::LET},
        {"if", TokenType::IF},
        {"while", TokenType::WHILE},
        {"print", TokenType::PRINT}
    };

    auto it = keywords.find(value);

    if (it != keywords.end()) {
        return {it->second, value};
    }

    return {TokenType::IDENTIFIER, value};
}

Token Lexer::scanNumber() {
    std::string value;

    while (std::isdigit(static_cast<unsigned char>(currentChar()))) {
        value += currentChar();
        advance();
    }

    return {TokenType::NUMBER, value};
}

Token Lexer::scanOperatorOrSymbol() {
    char c = currentChar();

    switch (c) {
        case '=':
            advance();

            if (currentChar() == '=') {
                advance();
                return {TokenType::EQUAL_EQUAL, "=="};
            }

            return {TokenType::ASSIGN, "="};

        case '+':
            advance();
            return {TokenType::PLUS, "+"};

        case '-':
            advance();
            return {TokenType::MINUS, "-"};

        case '*':
            advance();
            return {TokenType::MULTIPLY, "*"};

        case '/':
            advance();
            return {TokenType::DIVIDE, "/"};

        case '%':
            advance();
            return {TokenType::MODULO, "%"};

        case '<':
            advance();

            if (currentChar() == '=') {
                advance();
                return {TokenType::LESS_EQUAL, "<="};
            }

            return {TokenType::LESS, "<"};

        case '>':
            advance();

            if (currentChar() == '=') {
                advance();
                return {TokenType::GREATER_EQUAL, ">="};
            }

            return {TokenType::GREATER, ">"};

        case '!':
            advance();

            if (currentChar() == '=') {
                advance();
                return {TokenType::NOT_EQUAL, "!="};
            }

            return {TokenType::UNKNOWN, "!"};

        case '(':
            advance();
            return {TokenType::LPAREN, "("};

        case ')':
            advance();
            return {TokenType::RPAREN, ")"};

        case '{':
            advance();
            return {TokenType::LBRACE, "{"};

        case '}':
            advance();
            return {TokenType::RBRACE, "}"};

        case ';':
            advance();
            return {TokenType::SEMICOLON, ";"};

        default:
            advance();
            return {TokenType::UNKNOWN, std::string(1, c)};
    }
}

Token Lexer::nextToken() {
    skipWhitespace();

    if (currentChar() == '\0') {
        return {TokenType::END_OF_FILE, ""};
    }

    char c = currentChar();

    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        return scanIdentifierOrKeyword();
    }

    if (std::isdigit(static_cast<unsigned char>(c))) {
        return scanNumber();
    }

    return scanOperatorOrSymbol();
}
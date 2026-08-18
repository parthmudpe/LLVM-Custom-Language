#include <iostream>
#include <string>
#include "lexer/lexer.h"

int main() {
    std::string source = R"(
        let x = 10;
        let y = 20;

        if (x < y) {
            print(x + y);
        }
    )";

    Lexer lexer(source);

    Token token;

    do {
        token = lexer.nextToken();

        std::cout << tokenTypeToString(token.type);

        if (!token.value.empty()) {
            std::cout << " (" << token.value << ")";
        }

        std::cout << '\n';

    } while (token.type != TokenType::END_OF_FILE);

    return 0;
}
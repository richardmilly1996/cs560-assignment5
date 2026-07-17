#include <iostream>
#include "parser.h"

int main() {
    std::string input;
    Environment env;

    std::cout << "> ";
    while (std::getline(std::cin, input)) {
        if (input == "exit" || input == "quit") break;
        if (input.empty()) {
            std::cout << "> ";
            continue;
        }

        try {
            Lexer lexer(input);
            auto tokens = lexer.tokenize();

            Parser parser(tokens);
            auto ast = parser.parse();

            double result = ast->eval(env);

            if (!ast->isDeclaration()) {
                std::cout << result << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
        std::cout << "> ";
    }
    return 0;
}
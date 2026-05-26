#include <iostream>
#include <string>

#include "token.h"
#include "parser.h"
#include "error.h"

int main() {
    try {
        std::string line;
        std::cout << "Enter expression: ";
        std::getline(std::cin, line);

        if (line.empty())
            error("Empty input");

        // Step 1: Convert input string into tokens
        std::vector<Token> tokens = tokenize(line);

        // Step 2: Create parser object using tokens
        Parser parser(tokens);

        // Step 3: Parse and evaluate the expression
        double result = parser.parse();

        // Step 4: Print result
        std::cout << "Result = " << result << std::endl;
    }
    catch (const std::runtime_error& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}

#include <string>
#include <vector>
#include "token.h"
#include "parser.h"

extern "C" {

const char* evaluate(const char* input) {
    static std::string result;

    try {
        std::vector<Token> tokens = tokenize(input);
        Parser parser(tokens);
        double value = parser.parse();
        result = std::to_string(value);
    }
    catch (...) {
        result = "Error";
    }

    return result.c_str();
}

}

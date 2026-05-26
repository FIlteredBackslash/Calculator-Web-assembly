#include "parser.h"
#include "error.h"

#include <cmath>

/*
  Constructor
*/
Parser::Parser(const std::vector<Token>& t) : tokens(t) {}

/*
  Parses numeric literal.
*/
double Parser::parseNumber() {
    if (pos >= tokens.size() || tokens[pos].type != TokenType::Num)
        error("Expected number");

    double value = std::stod(tokens[pos].value);
    pos++;
    return value;
}

/*
  parseFactor handles:

  - Unary + and -
  - Numbers
  - Parentheses
  - Trigonometric functions

  Supported Trigonometric Functions:
  -----------------------------------
  sin(x)
  cos(x)
  tan(x)
  cot(x)   = 1 / tan(x)
  sec(x)   = 1 / cos(x)
  cosec(x) = 1 / sin(x)

  NOTE:
  - sin, cos, tan are provided by <cmath>
  - cot, sec, cosec are computed using reciprocal identities
  - All trig functions use radians
*/
double Parser::parseFactor() {
    double sign = 1.0;

    while (pos < tokens.size() &&
           tokens[pos].type == TokenType::Op &&
           (tokens[pos].value == "+" || tokens[pos].value == "-")) {

        if (tokens[pos].value == "-")
            sign = -sign;
        pos++;
    }

    if (pos >= tokens.size())
        error("Unexpected end of input");

    double value;

    if (tokens[pos].type == TokenType::Num) {
        value = parseNumber();
    }
    else if (tokens[pos].type == TokenType::lp) {
        pos++;
        value = parseExpression();

        if (pos >= tokens.size() || tokens[pos].type != TokenType::rp)
            error("Missing ')'");
        pos++;
    }
    else if (tokens[pos].type == TokenType::Func) {
        std::string func = tokens[pos].value;
        pos++;

        if (pos >= tokens.size() || tokens[pos].type != TokenType::lp)
            error("Expected '(' after function name");

        pos++; // skip '('

        double argument = parseExpression();

        if (pos >= tokens.size() || tokens[pos].type != TokenType::rp)
            error("Missing ')' after function argument");

        pos++; // skip ')'

        if (func == "sin")
            value = std::sin(argument);
        else if (func == "cos")
            value = std::cos(argument);
        else if (func == "tan")
            value = std::tan(argument);
        else if (func == "cot")
            value = 1.0 / std::tan(argument);
        else if (func == "sec")
            value = 1.0 / std::cos(argument);
        else if (func == "cosec")
            value = 1.0 / std::sin(argument);
        else
            error("Unknown function: " + func);
    }
    else {
        error("Expected number, '(' or function");
    }

    return sign * value;
}

/*
  Handles * and /
*/
double Parser::parseTerm() {
    double value = parseFactor();

    while (pos < tokens.size() &&
           tokens[pos].type == TokenType::Op &&
           (tokens[pos].value == "*" || tokens[pos].value == "/")) {

        std::string op = tokens[pos].value;
        pos++;

        double right = parseFactor();

        if (op == "/") {
            if (right == 0.0)
                error("Division by zero");
            value /= right;
        }
        else {
            value *= right;
        }
    }

    return value;
}

/*
  Handles + and -
*/
double Parser::parseExpression() {
    double value = parseTerm();

    while (pos < tokens.size() &&
           tokens[pos].type == TokenType::Op &&
           (tokens[pos].value == "+" || tokens[pos].value == "-")) {

        std::string op = tokens[pos].value;
        pos++;

        double right = parseTerm();

        if (op == "+") value += right;
        else value -= right;
    }

    return value;
}

/*
  Public parse entry point
*/
double Parser::parse() {
    double result = parseExpression();

    if (pos != tokens.size())
        error("Unexpected extra input");

    return result;
}

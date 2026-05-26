#include "token.h"
#include "error.h"
#include <cctype>   // For std::isdigit and std::isalpha

/*
  Tokenizer Implementation

  Purpose:
  --------
  Convert a raw input string (like "sin(3.5) + 2")
  into a structured list of tokens.

  Example:

  Input:
      "sin(3.5) + 2"

  Output:
      [
        {Func, "sin"},
        {lp, "("},
        {Num, "3.5"},
        {rp, ")"},
        {Op, "+"},
        {Num, "2"}
      ]

  This process is called "Lexical Analysis".
*/
std::vector<Token> tokenize(const std::string& code) {

    // Vector that will store the final tokens
    std::vector<Token> tokens;

    std::string current;

    /*
      hasDot ensures that a floating-point number
      contains at most ONE decimal point.

      Example:
          Valid: 12.34
          Invalid: 12.3.4
    */
    bool hasDot = false;

    for (size_t i = 0; i < code.size(); i++) {

        char c = code[i];

        if (c == ' ')
            continue;

        if (std::isdigit(c)) {

            current += c;
        }

        else if (c == '.') {

            if (hasDot)
                error("Invalid number format");

            hasDot = true;
            current += c;
        }

        /*
          =========================
          Case 3: Alphabetic character
          =========================

          This indicates a function name like:
              sin
              cos
              tan
              cot
              sec
              cosec
        */
        else if (std::isalpha(c)) {

            /*
              Before reading a function,
              flush any pending numeric token.

              Example:
                  "2sin(3)"
              We must push "2" before processing "sin".
            */
            if (!current.empty()) {
                tokens.push_back({ TokenType::Num, current });
                current.clear();
                hasDot = false;
            }

            /*
              Collect full function name.

              Example:
                  s → si → sin
            */
            std::string func;

            while (i < code.size() && std::isalpha(code[i])) {
                func += code[i];
                i++;
            }

            /*
              The loop advances 'i' one step too far.
              So we step back once to compensate.
            */
            i--;

            /*
              Push function token.
              Validation of function name happens in parser.
            */
            tokens.push_back({ TokenType::Func, func });
        }

        /*
          =========================
          Case 4: Operators or Parentheses
          =========================
        */
        else {

            /*
              If we were building a number,
              and now encountered a non-digit,
              we must finalize and store that number.
            */
            if (!current.empty()) {
                tokens.push_back({ TokenType::Num, current });
                current.clear();
                hasDot = false;
            }

            /*
              Check for valid operators and parentheses.
            */
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                tokens.push_back({ TokenType::Op, std::string(1, c) });
            }
            else if (c == '(') {
                tokens.push_back({ TokenType::lp, "(" });
            }
            else if (c == ')') {
                tokens.push_back({ TokenType::rp, ")" });
            }
            else {
                /*
                  If character is none of the valid cases,
                  it is illegal input.
                */
                error(std::string("Invalid character: ") + c);
            }
        }
    }

    /*
      After loop finishes,
      there may still be a number waiting to be pushed.

      Example:
          Input: "123"
          Loop ends without hitting operator.
          So we push it here.
    */
    if (!current.empty())
        tokens.push_back({ TokenType::Num, current });

    /*
      Return fully constructed token list.
    */
    return tokens;
}

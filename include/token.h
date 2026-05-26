#pragma once

#include <string>
#include <vector>

/*
  TokenType lists all valid token kinds.
*/
enum class TokenType {
    Num,   // numeric literal (floating-point)
    Op,    // operator (+ - * /)
    lp,    // '('
    rp,    // ')'
    Func   // function names (sin, cos, tan, cot, sec, cosec)
};

/*
  Token represents a single lexical unit.
*/
struct Token {
    TokenType type;
    std::string value;
};

/*
  Tokenizer:
  Converts raw input string into tokens.

  FLOAT SUPPORT:
  - Accepts digits and one decimal point per number.

  TRIGONOMETRY SUPPORT:
  - Accepts alphabetic sequences as function names.
  - Examples: sin, cos, tan, cot, sec, cosec
  - Tokenizer does NOT validate the function name.
  - Validation happens later inside the parser.
*/
std::vector<Token> tokenize(const std::string& code);

#pragma once
#include <cctype>
#include <string>
#include <vector>

enum class TokenType { LEFT_PAREN, RIGHT_PAREN, NUMBER, SYMBOL };

struct Token {
  TokenType type;
  std::string value;
};

std::vector<Token> tokenize(const std::string &input);

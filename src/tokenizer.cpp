#include "tokenizer.hpp"
#include <cctype>
#include <cstdlib>

bool is_number(const std::string &value);

std::vector<Token> tokenize(const std::string &input) {
  std::vector<Token> tokens;

  size_t i = 0;

  while (i < input.size()) {
    char c = input[i];

    if (std::isspace(static_cast<unsigned char>(c))) {
      ++i;
    } else if (c == '(') {
      tokens.push_back({TokenType::LEFT_PAREN, "("});
      ++i;
    } else if (c == ')') {
      tokens.push_back({TokenType::RIGHT_PAREN, ")"});
      ++i;
    } else {
      size_t start = i;

      while (i < input.size() &&
             !std::isspace(static_cast<unsigned char>(input[i])) &&
             input[i] != '(' && input[i] != ')') {
        ++i;
      }

      std::string value = input.substr(start, i - start);

      TokenType type = is_number(value) ? TokenType::NUMBER : TokenType::SYMBOL;
      tokens.push_back({type, value});
    }
  }

  return tokens;
}

// TODO : revise this
bool is_number(const std::string &value) {
  char *end;
  std::strtod(value.c_str(), &end);

  return end != value.c_str() && *end == '\0';
}

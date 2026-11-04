#pragma once
#include <cctype>
#include <string>
#include <vector>

std::vector<std::string> tokenize(const std::string &src) {
  std::vector<std::string> tokens;
  size_t i = 0;

  while (i < src.size()) {
    char c = src[i];

    if (std::isspace((unsigned char)c)) { // skip whitespace
      i++;
    } else if (c == '(' || c == ')') { // paren is its own token
      tokens.push_back(std::string(1, c));
      i++;
    } else { // atom: read until a delimiter
      size_t start = i;
      while (i < src.size() && !std::isspace((unsigned char)src[i]) &&
             src[i] != '(' && src[i] != ')')
        i++;
      tokens.push_back(src.substr(start, i - start));
    }
  }
  return tokens;
}

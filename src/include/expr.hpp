#pragma once

#include "tokenizer.hpp"

#include <string>
#include <vector>

struct Expr {
  enum class Type { NUMBER, SYMBOL, LIST };

  Type type;

  double number;
  std::string symbol;
  std::vector<Expr> elements;
};

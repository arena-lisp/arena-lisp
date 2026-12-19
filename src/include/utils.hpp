#include "expr.hpp"

#include <iostream>

inline void print_expression(const Expr &expr) {
  switch (expr.type) {
  case Expr::Type::NUMBER:
    std::cout << expr.number;
    break;

  case Expr::Type::SYMBOL:
    std::cout << expr.symbol;
    break;

  case Expr::Type::LIST:
    std::cout << "(";

    for (size_t i = 0; i < expr.elements.size(); ++i) {
      if (i > 0)
        std::cout << " ";

      print_expression(
          expr.elements[i]); /* The printer is also recursive like the parse! */
    }

    std::cout << ")";
    break;
  }
}

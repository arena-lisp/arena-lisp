#include "tokenizer.hpp"
#include <iostream>

int main() {
  for (auto &t : tokenize("(+ 1 (* 2 3))"))
    std::cout << "[" << t << "] ";
}

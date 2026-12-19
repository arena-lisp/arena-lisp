#include "evaluator.hpp"
#include "tokenizer.hpp"

#include <iostream>
#include <string>
#include <variant>

static void run(const std::string &source, Environment &env) {
  Value result = evaluate(tokenize(source), env);
  std::visit(
      [](const auto &value) { std::cout << std::boolalpha << value << '\n'; },
      result);
}

int main() {
  Environment env;

  run("(add 2 3)", env);             // 5
  run("(pow 2 10)", env);            // 1024
  run("(define x (add 2 3))", env);  // 5
  run("(pow x 2)", env);             // 25
  run("(< (pow 2 3) (+ 4 5))", env); // true
}

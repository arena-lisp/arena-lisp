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

  run("(if (> x 3) 100 200)", env); // 100
  run("(if (< x 3) 100 200)", env); // 200

  /* Only the taken branch runs, so the division by zero never happens. */
  run("(define y 0)", env);           // 0
  run("(if (= y 0) 0 (/ 1 y))", env); // 0

  run("(if (and (> x 0) (< x 10)) (pow x 2) (add x 1))", env); // 25

  /* Nested if */
  run("(if (< x 3) 1 (if (< x 10) 2 3))", env); // 2
}

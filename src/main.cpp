#include "evaluator.hpp"
#include "tokenizer.hpp"

#include <exception>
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
  std::string line;

  while (std::cout << "> " && std::getline(std::cin, line)) {
    if (line.find_first_not_of(" \t\r") == std::string::npos)
      continue; /* empty line */

    try {
      run(line, env);
    } catch (const std::exception &e) {
      std::cerr << "error: " << e.what() << '\n';
    }
  }
}

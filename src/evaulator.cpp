#include "evaluator.hpp"
#include "functions.hpp"
#include "value.hpp"
#include <stdexcept>
#include <variant>

#include "custom_functions.hpp" /* User-defined functions are defined here */

/* A simple top-down parser using the "recursive descent". */

class Evaluator {
public:
  explicit Evaluator(const std::vector<Token> &tokens, Environment &env)
      : tokens(tokens), env(env) {}

  Value evaluate_expression() {
    const Token &token = read_token();

    switch (token.type) {
    case TokenType::NUMBER:
      return std::stod(token.value);
    case TokenType::SYMBOL:
      return lookup_symbol(token.value);
    case TokenType::LEFT_PAREN:
      return evaluate_list();
    case TokenType::RIGHT_PAREN:
      throw std::runtime_error("Unexpected closing parenthesis");
    }
    throw std::runtime_error("Unexpected token");
  }

  bool at_end() const { return pos >= tokens.size(); }

private:
  const std::vector<Token> &tokens;
  size_t pos = 0;
  Environment &env;

  /* Token helpers */

  bool at_right_paren() const {
    return !at_end() && tokens[pos].type == TokenType::RIGHT_PAREN;
  }

  const Token &read_token() {
    if (at_end())
      throw std::runtime_error("Unexpected end of input");
    return tokens[pos++];
  }

  const Token &read_symbol(const char *error_msg) {
    if (at_end() || tokens[pos].type != TokenType::SYMBOL)
      throw std::runtime_error(error_msg);
    return tokens[pos++];
  }

  void expect_right_paren() {
    if (at_end())
      throw std::runtime_error("Missing closing parenthesis");
    if (!at_right_paren())
      throw std::runtime_error("Expected closing parenthesis");
    ++pos;
  }

  /* Evaluation helpers */

  Value lookup_symbol(const std::string &name) const {
    auto it = env.find(name);
    if (it == env.end())
      throw std::runtime_error("Undefined symbol: " + name);
    return it->second;
  }

  const std::string &read_operator() {
    const Token &op = read_token();
    if (op.type != TokenType::SYMBOL)
      throw std::runtime_error("Expected an operator");
    return op.value;
  }

  Value evaluate_list() {
    const std::string &op = read_operator();

    Value result = (op == "define") ? evaluate_define()
                   : (op == "if")   ? evaluate_if()
                                    : evaluate_call(op);

    expect_right_paren();
    return result;
  }

  Value evaluate_if() {
    bool condition = boolean(evaluate_expression());

    if (condition) {
      Value result = evaluate_expression();
      skip_expression();
      return result;
    }

    skip_expression();
    return evaluate_expression();
  }

  void skip_expression() {
    const Token &first = read_token();

    if (first.type == TokenType::RIGHT_PAREN)
      throw std::runtime_error("Expected an expression");
    if (first.type != TokenType::LEFT_PAREN)
      return;

    int depth = 1;
    while (depth > 0) {
      TokenType type = read_token().type;
      if (type == TokenType::LEFT_PAREN)
        ++depth;
      else if (type == TokenType::RIGHT_PAREN)
        --depth;
    }
  }

  Value evaluate_define() {
    const std::string &name = read_symbol("Expected a variable name").value;

    if (at_end() || at_right_paren())
      throw std::runtime_error("Expected a value");

    Value value = evaluate_expression();
    env[name] = value;
    return value;
  }

  Args evaluate_args() {
    Args args;
    while (!at_end() && !at_right_paren())
      args.push_back(evaluate_expression());
    return args;
  }

  static void check_arity(const FunctionEntry &fn, const Args &args,
                          const std::string &name) {
    if (args.size() < fn.min_args || args.size() > fn.max_args)
      throw std::runtime_error("Wrong number of arguments for " + name);
  }

  Value evaluate_call(const std::string &name) {
    const FunctionEntry *fn = find_function(name);

    if (!fn)
      fn = find_custom_function(
          name); /* This is how we load a custom function */
    if (!fn)
      throw std::runtime_error("Unknown operator: " + name);

    Args args = evaluate_args();
    check_arity(*fn, args, name);

    return fn->fn(args);
  }
};

Value evaluate(const std::vector<Token> &tokens, Environment &env) {
  Evaluator evaluator(tokens, env);

  Value result = evaluator.evaluate_expression();

  if (!evaluator.at_end())
    throw std::runtime_error("Unexpected token after expression");

  return result;
}

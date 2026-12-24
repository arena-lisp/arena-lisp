#include "evaluator.hpp"
#include "functions.hpp"
#include "value.hpp"
#include <stdexcept>

#include "custom_functions.hpp"

/* Recursive descent parser and evaluator. Hence, one function per grammar rule
   for:

     Program ::= Expr EOF
     Expr    ::= Atom | List
     Atom    ::= NUMBER | SYMBOL
     List    ::= "(" Form ")"
     Form    ::= "define" SYMBOL Expr
               | "if" Expr Expr Expr
               | CallOp Expr*
     CallOp  ::= SYMBOL \ {"define", "if"}
     Expr*   ::= Expr Expr* | empty

   The untaken branch of an "if" goes through the same rules with active = false
   (an arguemnt it receives): As an example for `(if (< 1 2) 10 (define x 5))`,
   (< 1 2) is true and 10 is parsed with active = true, so 10 gets returned. */

class Parser {
public:
  Parser(const std::vector<Token> &tokens, Environment &env)
      : tokens(tokens), env(env) {}

  /* Program ::= Expr EOF */
  Value program() {
    Value result = expr(true);
    if (!at_end())
      throw std::runtime_error("Unexpected token after expression");
    return result;
  }

private:
  const std::vector<Token> &tokens;
  size_t pos = 0;
  Environment &env;

  /* Token helpers */

  bool at_end() const { return pos >= tokens.size(); }

  /* The next token, without consuming it */
  const Token &next_token() const {
    if (at_end())
      throw std::runtime_error("Unexpected end of input");
    return tokens[pos];
  }

  const Token &advance() {
    const Token &token = next_token();
    ++pos;
    return token;
  }

  bool at_right_paren() const {
    return !at_end() && tokens[pos].type == TokenType::RIGHT_PAREN;
  }

  void expect_right_paren() {
    if (at_end())
      throw std::runtime_error("Missing closing parenthesis");
    if (!at_right_paren())
      throw std::runtime_error("Expected closing parenthesis");
    ++pos;
  }

  /* Grammar rules */

  /* Expr ::= Atom | List */
  Value expr(bool active) {
    return next_token().type == TokenType::LEFT_PAREN ? list(active)
                                                      : atom(active);
  }

  /* Atom ::= NUMBER | SYMBOL */
  Value atom(bool active) {
    const Token &token = advance();

    if (token.type == TokenType::NUMBER)
      return active ? std::stod(token.value) : 0.0;
    if (token.type == TokenType::SYMBOL)
      return active ? lookup_symbol(token.value) : Value{0.0};

    throw std::runtime_error("Unexpected closing parenthesis");
  }

  /* List ::= "(" Form ")" */
  Value list(bool active) {
    advance(); /* "(", already checked by expr */
    Value result = form(active);
    expect_right_paren();
    return result;
  }

  /* Form ::= "define" SYMBOL Expr | "if" Expr Expr Expr | CallOp Expr* */
  Value form(bool active) {
    const Token &head = next_token();
    if (head.type != TokenType::SYMBOL)
      throw std::runtime_error("Expected an operator");

    if (head.value == "define")
      return define_form(active);
    if (head.value == "if")
      return if_form(active);
    return call_form(active);
  }

  /* "define" SYMBOL Expr */
  Value define_form(bool active) {
    advance(); /* "define" */

    if (at_end() || next_token().type != TokenType::SYMBOL)
      throw std::runtime_error("Expected a variable name");
    const std::string &name = advance().value;

    if (at_end() || at_right_paren())
      throw std::runtime_error("Expected a value");

    Value value = expr(active);
    if (active)
      env[name] = value;
    return value;
  }

  /* "if" Expr Expr Expr */
  Value if_form(bool active) {
    advance(); /* "if" */

    Value test = expr(active);
    bool condition = active && boolean(test);

    Value then_value = expr(active && condition);
    Value else_value = expr(active && !condition);

    return condition ? then_value : else_value;
  }

  /* CallOp Expr* */
  Value call_form(bool active) {
    const std::string &name = call_op();
    const FunctionEntry *fn = active ? &lookup_function(name) : nullptr;

    Args args;
    /* expr_star recursively calls itself and adds expr's (atom or result of a
     * call, etc) to the args */
    expr_star(args, active);

    if (!active)
      return 0.0;

    check_arity(*fn, args, name);
    return fn->fn(args);
  }

  /* CallOp ::= SYMBOL \ {"define", "if"}, the exclusion is done in form() */
  const std::string &call_op() { return advance().value; }

  /* Expr* ::= Expr Expr* | empty */
  void expr_star(Args &args, bool active) {
    if (at_end() || at_right_paren())
      return; /* empty */

    args.push_back(expr(active));
    expr_star(args, active);
  }

  /* Semantics */

  Value lookup_symbol(const std::string &name) const {
    auto it = env.find(name);
    if (it == env.end())
      throw std::runtime_error("Undefined symbol: " + name);
    return it->second;
  }

  static const FunctionEntry &lookup_function(const std::string &name) {
    const FunctionEntry *fn = find_function(name);
    if (!fn)
      fn = find_custom_function(name); /* user-defined functions */
    if (!fn)
      throw std::runtime_error("Unknown operator: " + name);
    return *fn;
  }

  static void check_arity(const FunctionEntry &fn, const Args &args,
                          const std::string &name) {
    if (args.size() < fn.min_args || args.size() > fn.max_args)
      throw std::runtime_error("Wrong number of arguments for " + name);
  }
};

Value evaluate(const std::vector<Token> &tokens, Environment &env) {
  return Parser(tokens, env).program();
}

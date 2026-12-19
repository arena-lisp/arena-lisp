# arena-lisp

`arena-lisp` is a tiny Lisp interpreter written in C++17 that evaluates [s-expressions](https://en.wikipedia.org/wiki/S-expression).

This Lisp interpreter is intentionally minimal, and designed to be used in resource-constrained devices like microcontroller units (MCUs).
It supports `define`, `if`, arithmetic (`+`, `-`, `*`, `/`), comparisons (`<`, `>`, `<=`, `>=`, `=`, `!=`) and boolean logic (`and`, `or`, `not`).
More complicated tasks are handled by user-defined C++ functions, which are defined and registered in `arena-lisp`. 
This procedure is explained below.

## Custom functions
To define custom functions and evaluate s-expressions via `arena-lisp`, we shall add them in `src/include/custom_functions.hpp` as `inline` functions that take `const Args &` and return a `Value`.
As an example, that file already contains:

```cpp
inline Value custom_pow(const Args &a) {
  return std::pow(num(a[0]), num(a[1]));
}
```

Then, an entry is added to the `CUSTOM_FUNCTIONS` table in the same file:

```cpp
inline constexpr FunctionEntry CUSTOM_FUNCTIONS[] = {
    ...
    {"pow", 2, 2, custom_pow}, /* name, min args, max args */
    ...
};
```

Finally, the `pow` function can be called from s-expressions as:

```cpp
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

  const std::string expr = "(if (> x 4) (pow x 2) (if (= x 3) (pow 2 x) 0))";

  run("(define x 5)", env);
  run(expr, env); // 5 > 4, so 5^2 = 25

  run("(define x 3)", env);
  run(expr, env); // not > 4, equals 3, so 2^3 = 8

  run("(define x 1)", env);
  run(expr, env); // neither, so 0
}
```

## More examples
A more comprehensive example that evaluates different s-expressions is given below:

```cpp
int main() {
  Environment env;

  run("(+ 2 3)", env);               // 5
  run("(pow 2 10)", env);            // 1024
  run("(define x (+ 2 3))", env);    // 5
  run("(pow x 2)", env);             // 25
  run("(< (pow 2 3) (+ 4 5))", env); // true

  run("(if (> x 3) 100 200)", env);  // 100
  run("(if (< x 3) 100 200)", env);  // 200

  /* Only the taken branch is evaluated, so there is no division by zero. */
  run("(define y 0)", env);            // 0
  run("(if (= y 0) 0 (/ 1 y))", env);  // 0

  run("(if (and (> x 0) (< x 10)) (pow x 2) (+ x 1))", env); // 25

  /* Nested if */
  run("(if (< x 3) 1 (if (< x 10) 2 3))", env); // 2
}
```

## Build
Simply `cd` into the root of the project and run `make`.
`make` would then run:

```bash
g++ -std=c++17 -Wall -Wextra -Isrc/include src/*.cpp -o arena-lisp
```

## License

This project is licensed under the GNU General Public License version 3.0. See the `LICENSE` file for details.

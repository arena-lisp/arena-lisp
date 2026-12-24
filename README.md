# arena-lisp

`arena-lisp` is a tiny Lisp interpreter written in C++17 that evaluates [s-expressions](https://en.wikipedia.org/wiki/S-expression).

This Lisp interpreter is intentionally minimal, and designed to be used in resource-constrained devices like microcontroller units (MCUs).
It supports `define`, `if`, arithmetic (`+`, `-`, `*`, `/`), comparisons (`<`, `>`, `<=`, `>=`, `=`, `!=`) and boolean logic (`and`, `or`, `not`).

Once `arena-lisp` is compiled and executed, it gives a REPL which can be interpret the following example Lisp code:

```bash
$ ./arena-lisp
> (+ 2 3)
5
> (pow 2 10)
1024
> (define x (+ 2 3))
5
> (if (> x 3) 100 200)
100
> (if (< x 3) 100 200)
200
}
```

More complicated tasks are handled by user-defined C++ functions, which are defined and registered in `arena-lisp`.
This procedure is explained below.

To define custom functions and evaluate s-expressions via `arena-lisp`, we shall add such functions to `src/include/custom_functions.hpp` as `inline` functions that take `const Args &` and return a `Value`.
As an example, that file already contains:

```cpp
inline Value custom_pow(const Args &a) {
  return std::pow(num(a[0]), num(a[1]));
}
```

Then, the `CUSTOM_FUNCTIONS` table in the same file contains an entry for it:

```cpp
inline constexpr FunctionEntry CUSTOM_FUNCTIONS[] = {
    ...
    {"pow", 2, 2, custom_pow}, /* name, min args, max args */
    ...
};
```

Finally, the `pow` function can be used in s-expressions as follows:

```cpp
int main() {
  Environment env;
  run("(pow 2 10)", env);            // 1024
  run("(< (pow 2 3) (+ 4 5))", env); // true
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

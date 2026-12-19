#pragma once

#include "value.hpp"

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <variant>
#include <vector>

using Args = std::vector<Value>;
using Builtin = Value (*)(const Args &);

constexpr size_t VARIADIC = std::numeric_limits<size_t>::max();

struct FunctionEntry {
  std::string_view name;
  size_t min_args;
  size_t max_args;
  Builtin fn;
};

namespace fn_detail {

inline double num(const Value &v) {
  if (!std::holds_alternative<double>(v))
    throw std::runtime_error("Expected numeric arguments");
  return std::get<double>(v);
}

inline bool boolean(const Value &v) {
  if (!std::holds_alternative<bool>(v))
    throw std::runtime_error("Expected boolean arguments");
  return std::get<bool>(v);
}

} // namespace fn_detail

using fn_detail::boolean;
using fn_detail::num;

/* Arithmetic */
inline Value add(const Args &a) {
  double r = 0;
  for (auto &v : a)
    r += num(v);
  return r;
}

inline Value sub(const Args &a) {
  double r = num(a[0]);
  for (size_t i = 1; i < a.size(); ++i)
    r -= num(a[i]);
  return r;
}

inline Value mul(const Args &a) {
  double r = 1;
  for (auto &v : a)
    r *= num(v);
  return r;
}

inline Value div(const Args &a) {
  double r = num(a[0]);
  for (size_t i = 1; i < a.size(); ++i) {
    double d = num(a[i]);
    if (d == 0)
      throw std::runtime_error("Division by zero");
    r /= d;
  }
  return r;
}

/* Comparison */
inline Value gt(const Args &a) { return num(a[0]) > num(a[1]); }
inline Value ge(const Args &a) { return num(a[0]) >= num(a[1]); }
inline Value lt(const Args &a) { return num(a[0]) < num(a[1]); }
inline Value le(const Args &a) { return num(a[0]) <= num(a[1]); }
inline Value eq(const Args &a) { return num(a[0]) == num(a[1]); }
inline Value ne(const Args &a) { return num(a[0]) != num(a[1]); }

/* Logic */
inline Value logic_and(const Args &a) {
  bool r = true;
  for (auto &v : a) /* type check every argument */
    r = boolean(v) && r;
  return r;
}

inline Value logic_or(const Args &a) {
  bool r = false;
  for (auto &v : a)
    r = boolean(v) || r;
  return r;
}

inline Value logic_not(const Args &a) { return !boolean(a[0]); }

/* The table: adding a function = write it above, add one row here. */
inline constexpr FunctionEntry FUNCTIONS[] = {
    {"+", 1, VARIADIC, add},     {"-", 1, VARIADIC, sub},
    {"*", 1, VARIADIC, mul},     {"/", 1, VARIADIC, div},
    {">", 2, 2, gt},             {">=", 2, 2, ge},
    {"<", 2, 2, lt},             {"<=", 2, 2, le},
    {"=", 2, 2, eq},             {"!=", 2, 2, ne},
    {"and", 1, VARIADIC, logic_and}, {"or", 1, VARIADIC, logic_or},
    {"not", 1, 1, logic_not},
};

inline const FunctionEntry *find_function(std::string_view name) {
  for (const auto &f : FUNCTIONS)
    if (f.name == name)
      return &f;
  return nullptr;
}

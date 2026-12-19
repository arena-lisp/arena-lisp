#pragma once

#include "functions.hpp"
#include "value.hpp"

#include <cmath>
#include <string_view>

/* Signature must be: Value f(const Args &) */

inline Value custom_add(const Args &a) { return num(a[0]) + num(a[1]); }

inline Value custom_pow(const Args &a) {
  return std::pow(num(a[0]), num(a[1]));
}

/* The table: adding a function = write it above, add one row here. */
inline constexpr FunctionEntry CUSTOM_FUNCTIONS[] = {
    {"add", 2, 2, custom_add},
    {"pow", 2, 2, custom_pow},
};

inline const FunctionEntry *find_custom_function(std::string_view name) {
  for (const auto &f : CUSTOM_FUNCTIONS)
    if (f.name == name)
      return &f;
  return nullptr;
}

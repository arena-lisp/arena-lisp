#pragma once

#include "env.hpp"
#include "tokenizer.hpp"
#include "value.hpp"

#include <vector>

Value evaluate(const std::vector<Token> &tokens, Environment &env);

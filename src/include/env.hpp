#pragma once

#include "value.hpp"
#include <string>
#include <unordered_map>

using Environment = std::unordered_map<std::string, Value>;
